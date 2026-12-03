# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
import json
import os
from pathlib import Path
import pty
import subprocess
import sys
import tempfile
import termios
import time
import tkinter as tk
import unittest
from unittest.mock import patch
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'app'))
from console import Console, Model, frame, read_replay, Serial
from contract import FIELDS, POLICY, validate, transition, eligible

def baseline():
    s=dict.fromkeys(FIELDS,0)
    s.update(now=20,valid=15,phase=1,stable=5,observed=17)
    return s

def snapshot(ops):
    """Accounting-only fixture: deliberately permits illegal policy words."""
    s=baseline()
    for tag,alloc in ops:
        s['now']+=24; s['observed']+=24; s['attempts']+=1
        if alloc:
            s['queued']+=bool(s['active']); s['active']|=1<<tag
            s['launched']+=1; s['use'+str(tag)]+=1; s['stamp'+str(tag)]=s['launched']
            s['depth']+=1; s['peak']=max(s['peak'],s['depth'])
        else:
            s['active']&=~(1<<tag); s['depth']-=1; s['completed']+=1
            s['rounds']+=not s['active']
    return s

def stream(*states):
    return frame('P',POLICY)+b''.join(frame('S',[s[k] for k in FIELDS]) for s in states)

class ContractTests(unittest.TestCase):
    def test_c_fixture(self):
        m=Model('synthetic C fixture','replay')
        m.feed(subprocess.check_output([ROOT/'firmware/build/fixture'])); m.finish()
        self.assertEqual((m.errors,m.frozen),(0,''))
        self.assertEqual(m.latest['faults'],1)
        self.assertEqual((m.latest['active'],m.latest['completed']),(7,0))
    def test_immediate_reuse(self):
        s=snapshot([(1,True),(1,False)]*4)
        validate(s); self.assertEqual(s['stamp1'],4)
    def test_bridge_neighbors_block_hidden_return(self):
        for center in (1,2):
            ops=[(i,True) for i in (center-1,center,center+1)]
            a=snapshot(ops); b=snapshot(ops+[(center,False),(center,True)])
            validate(a); validate(b)
            self.assertIn('neighbors',transition(a,b,48))
            m=Model('CRC-valid impossible return','replay'); m.feed(stream(a,b))
            self.assertIn('neighbors',m.frozen)
    def test_neighbor_may_release_then_reenter(self):
        ops=[(0,True),(1,True),(2,True)]
        a=snapshot(ops); b=snapshot(ops+[(0,False),(1,False),(0,True)])
        validate(a); validate(b); self.assertEqual(transition(a,b,72),'')
    def test_invalid_counts(self):
        for k,v in [('active',1),('use0',1),('depth',1),('peak',5),('rounds',1),('faults',3),('now',True),('stamp0',1)]:
            with self.subTest(k=k):
                s=baseline(); s[k]=v
                with self.assertRaises(ValueError): validate(s)
    def test_impossible_split_fault(self):
        s=snapshot([(0,True)])
        s.update(halted=1,valid=0,faults=1,rejected=1,attempts=2)
        m=Model('forged split fault','replay'); m.feed(stream(s))
        self.assertEqual(m.errors,1); self.assertIsNone(m.latest)
    def test_orphan_duplicate_fault_context(self):
        for fault,ops in [(2,[(0,True)]),(4,[])]:
            s=snapshot(ops); s.update(halted=1,valid=0,faults=fault,rejected=1)
            s['attempts']+=1
            with self.assertRaises(ValueError): validate(s)
    def test_stamp_migration(self):
        a=snapshot([(0,True),(1,True)])
        b=dict(a,now=a['now']+100,observed=a['observed']+100,stamp0=2,stamp1=1)
        validate(b); self.assertTrue(transition(a,b,100))
    def test_halted_immutable(self):
        a=snapshot([(0,True),(1,True),(2,True)])
        a.update(levels=9,halted=1,valid=0,faults=1,rejected=1,attempts=4)
        b=dict(a,now=a['now']+100,observed=a['observed']+100)
        m=Model('test','replay'); m.feed(stream(a,b)); self.assertIn('Halted evidence',m.frozen)
    def test_halted_timestamps_never_live(self):
        a=snapshot([(0,True),(1,True),(2,True)])
        a.update(levels=9,halted=1,valid=0,faults=1,rejected=1,attempts=4)
        m=Model('test','live'); m.connected=True
        with patch('console.time.monotonic',return_value=10): m.feed(stream(a))
        with patch('console.time.monotonic',return_value=10.1):
            m.feed(stream(dict(a,now=a['now']+100)))
            self.assertFalse(m.live())
    def test_continuing_tracking_cannot_skip_acquisition(self):
        a=baseline(); b=dict(a,now=120,observed=18)
        validate(b); self.assertTrue(transition(a,b,100))
    def test_parser_recovery_and_tail(self):
        m=Model('test','replay'); m.feed(b'x'*900+b'GD1,S,1'+stream(baseline())); m.finish()
        self.assertGreater(m.errors,0); self.assertEqual(m.latest,baseline())
        n=m.errors; m.feed(b'GD1,S,1*0000\n'); self.assertGreater(m.errors,n)
        m.feed(b'GD1,S'); n=m.errors; m.finish(); self.assertEqual(m.errors,n+1)
    def test_policy_reset(self):
        m=Model('test','replay'); m.feed(frame('P',[3,1,5,4,2,1])); self.assertTrue(m.frozen)
        m=Model('test','replay'); m.feed(stream(baseline())+frame('B',[42])); self.assertTrue(m.frozen)
    def test_live_stale_duplicate(self):
        m=Model('test','live'); m.connected=True
        with patch('console.time.monotonic',return_value=10): m.feed(stream(baseline()))
        b=dict(baseline(),now=120,observed=117)
        with patch('console.time.monotonic',return_value=10.1):
            m.feed(stream(b)); self.assertTrue(m.live())
        with patch('console.time.monotonic',return_value=12):
            m.feed(stream(b)); self.assertFalse(m.live())
            m.feed(stream(dict(b,now=220,observed=217))); self.assertTrue(m.frozen)
    def test_export_bounds_and_restore(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'export.json'; m=Model('test','replay'); m.export(p)
            self.assertEqual(p.stat().st_mode&0o777,0o600)
            with self.assertRaises(FileExistsError): m.export(p)
            p=Path(d)/'fifo'; os.mkfifo(p)
            with self.assertRaises(ValueError): read_replay(p)
            p=Path(d)/'huge'; p.write_bytes(b'x'*(2*1024*1024+1))
            with self.assertRaises(ValueError): read_replay(p)
        with self.assertRaises((OSError,termios.error)): Serial('/dev/null')
        master,slave=pty.openpty(); old=termios.tcgetattr(slave)
        try:
            with patch('console.termios.tcflush',side_effect=OSError('injected')):
                with self.assertRaises(OSError): Serial(os.ttyname(slave))
            self.assertEqual(old,termios.tcgetattr(slave))
        finally: os.close(master); os.close(slave)

class GuiTests(unittest.TestCase):
    def test_legal_screens(self):
        root=tk.Tk(); app=Console(root)
        try:
            with tempfile.TemporaryDirectory() as d:
                p=Path(d)/'fixture'
                p.write_bytes(subprocess.check_output([ROOT/'firmware/build/fixture','legal']))
                app.load(p); root.update()
                self.assertIn('Next releasable tag: [1, 3]',app.summary.get('1.0','end'))
                self.assertIn('Occupied intervals: [[1], [3]]',app.summary.get('1.0','end'))
                self.assertEqual((app.model.errors,app.model.frozen),(0,''))
                self.assertEqual(app.model.latest['halted'],0)
                self.assertEqual(app.history.get('1.0','end').count("'now':"),len(app.model.history))
        finally: app.close(); root.destroy()
    def test_live_replay_screens_and_export(self):
        root=tk.Tk(); app=Console(root); master,slave=pty.openpty(); old=termios.tcgetattr(slave)
        try:
            app.path.set(os.ttyname(slave)); app.connect()
            os.write(master,stream(snapshot([(0,True)])))
            for _ in range(10): root.update(); time.sleep(.025)
            self.assertEqual(app.model.latest['use0'],1)
            self.assertIn('Next releasable tag: [0]',app.summary.get('1.0','end'))
            self.assertEqual(len(app.tabs.tabs()),3)
            for tab in app.tabs.tabs(): app.tabs.select(tab); root.update()
            app.connect(); self.assertIn('Disconnect',app.message)
            app.disconnect(); self.assertEqual(old,termios.tcgetattr(slave))
            app.connect(); os.close(master); master=None
            for _ in range(10): root.update(); time.sleep(.025)
            self.assertFalse(app.model.connected)
            with tempfile.TemporaryDirectory() as d:
                p=Path(d)/'fixture'; p.write_bytes(subprocess.check_output([ROOT/'firmware/build/fixture']))
                app.load(p); root.update()
                self.assertEqual(app.model.latest['faults'],1)
                self.assertIn('live interval split',app.summary.get('1.0','end'))
                app.path.set('/dev/null'); app.connect(); self.assertTrue(app.message)
                self.assertEqual(app.model.origin,'replay')
                out=Path(d)/'report.json'
                with patch('console.filedialog.asksaveasfilename',return_value=str(out)): app.export()
                saved=json.loads(out.read_text()); self.assertEqual(saved['latest']['active'],7)
                self.assertEqual(saved['author'],'jayis1'); self.assertFalse(saved['live'])
                with patch('console.filedialog.asksaveasfilename',return_value=str(out)): app.export()
                self.assertNotIn('Saved private',app.message)
        finally:
            app.close(); root.destroy(); os.close(slave)
            if master is not None: os.close(master)

if __name__=='__main__': unittest.main()
