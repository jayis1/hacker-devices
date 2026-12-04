# Author: jayis1. Synthetic software verification, not hardware measurements.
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
import console as app
from contract import FIELDS, validate

class EvidenceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data=subprocess.check_output([str(ROOT/'firmware/build/fixture')])

    def model(self):
        m=app.Model('synthetic C encoder','replay')
        m.feed(self.data); m.finish()
        return m

    def test_real_encoder(self):
        m=self.model()
        self.assertTrue(m.policy)
        self.assertEqual(m.errors,0)
        self.assertFalse(m.frozen)
        self.assertEqual(len(m.history),13)
        self.assertEqual(m.latest['starts'],3)
        self.assertEqual(m.latest['ends'],3)
        self.assertEqual(m.latest['long_cycles'],3)
        self.assertFalse(m.live())

    def test_real_encoder_gap_and_halt(self):
        for mode in ['gap','halt']:
            data=subprocess.check_output([str(ROOT/'firmware/build/fixture'),mode])
            m=app.Model('synthetic '+mode,'replay'); m.feed(data); m.finish()
            self.assertFalse(m.frozen)
            self.assertEqual(m.errors,0)
            self.assertEqual(m.latest['abandoned'],1)
            self.assertEqual(m.latest['halted'],int(mode=='halt'))
            self.assertEqual(m.latest['starts'],1 if mode=='halt' else 2)

    def test_impossible_crc_valid(self):
        m=self.model()
        s=dict(m.latest); s['ends']+=1
        with self.assertRaises(ValueError): validate(s)
        m.feed(app.frame('S',[s[k] for k in FIELDS]))
        self.assertEqual(m.errors,1)
        s=dict(m.latest); s['blocked_a']=0
        m.feed(app.frame('S',[s[k] for k in FIELDS]))
        self.assertEqual(m.errors,2)

    def test_sparse_run_growth(self):
        m=self.model()
        # Unchanged cumulative cycle exposure cannot enlarge maximum.
        s=dict(m.latest); s['now']+=100; s['maximum']+=1
        validate(s)
        m.feed(app.frame('S',[s[k] for k in FIELDS]))
        self.assertTrue(m.frozen)

    def test_framing_policy_tail(self):
        m=app.Model('partial','replay')
        m.feed(b'CY1,S,123'+self.data); m.finish()
        self.assertEqual(m.errors,1)
        m.feed(b'CY1,S,'); m.finish()
        self.assertEqual(m.errors,2)
        with self.assertRaises(ValueError): app.Model('empty','replay').finish()
        m.feed(app.frame('P',[3,1,100,0]))
        self.assertTrue(m.frozen)

    def test_gap_and_terminal_budgets(self):
        p=dict(self.model().history[0])
        cases=[]
        cases.append(dict(p,now=p['now']+1,gaps=1,missed=100,valid=0,ready=0,faults=8))
        cases.append(dict(p,now=p['now']+2,gaps=1,missed=1,observed=p['observed']+2,faults=8))
        for fault in [16,32]:
            cases.append(dict(p,now=p['now']+1,valid=0,ready=0,halted=1,faults=fault))
        for s in cases:
            # Use a fresh session; one frozen case must not mask another.
            m=app.Model('negative','replay')
            m.feed(app.frame('P',[3,1,100,1])+app.frame('S',[p[k] for k in FIELDS]))
            m.feed(app.frame('S',[s[k] for k in FIELDS]))
            self.assertTrue(m.frozen or m.errors,s)

    def test_threshold_then_closure(self):
        p=dict.fromkeys(FIELDS,0)
        p.update(now=500,levels=15,valid=15,ready=1,observed=300,
                 starts=2,ends=1,active=1,run=99,maximum=100,cycle_ticks=199,
                 long_cycles=1,blocked_a=199,blocked_b=199,faults=3)
        s=dict(p,now=502,levels=7,observed=302,ends=2,active=0,run=0,
               cycle_ticks=200,blocked_a=200,blocked_b=200)
        for correct in [False,True]:
            m=app.Model('threshold closure','replay')
            m.feed(app.frame('P',[3,1,100,1])+app.frame('S',[p[k] for k in FIELDS]))
            s['long_cycles']=2 if correct else 1
            m.feed(app.frame('S',[s[k] for k in FIELDS]))
            self.assertEqual(bool(m.frozen),not correct)

    def test_reset_and_duplicate(self):
        m=self.model(); s=dict(m.latest)
        m.feed(app.frame('S',[s[k] for k in FIELDS]))
        self.assertFalse(m.frozen)
        s['tx_fail']+=1
        m.feed(app.frame('S',[s[k] for k in FIELDS]))
        self.assertIn('duplicate',m.frozen)
        m=self.model(); m.feed(app.frame('B',[42]))
        self.assertIn('Boot',m.frozen)

    def test_private_export_and_replay_limits(self):
        with tempfile.TemporaryDirectory() as d:
            path=Path(d)/'evidence.json'; m=self.model(); m.export(path)
            self.assertEqual(path.stat().st_mode&0o777,0o600)
            self.assertEqual(json.loads(path.read_text())['author'],'jayis1')
            with self.assertRaises(FileExistsError): m.export(path)
            fifo=Path(d)/'fifo'; os.mkfifo(fifo)
            with self.assertRaises(ValueError): app.read_replay(fifo)
            large=Path(d)/'large'; large.write_bytes(b'0'*(app.FILE_LIMIT+1))
            with self.assertRaises(ValueError): app.read_replay(large)

    def test_freshness_and_backlog(self):
        lines=self.data.splitlines(keepends=True)
        m=app.Model('mock clock','live'); m.connected=True
        with patch.object(app.time,'monotonic',return_value=10):
            m.feed(b''.join(lines[:3])); self.assertFalse(m.live())
        with patch.object(app.time,'monotonic',return_value=10.1):
            m.feed(lines[3]); self.assertTrue(m.live())
        with patch.object(app.time,'monotonic',return_value=12):
            m.feed(lines[4]); self.assertFalse(m.live())
            self.assertIn('pause',m.frozen)

class GuiTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data=subprocess.check_output([str(ROOT/'firmware/build/fixture')])

    def test_real_tk_pty(self):
        root=tk.Tk(); root.withdraw(); ui=app.Console(root)
        master,slave=pty.openpty(); before=termios.tcgetattr(slave)
        try:
            ui.path.set(os.ttyname(slave)); ui.connect()
            self.assertIsNotNone(ui.port)
            first=ui.port; ui.connect(); self.assertIs(ui.port,first)
            for line in self.data.splitlines(keepends=True):
                os.write(master,line)
                deadline=time.monotonic()+.1
                while time.monotonic()<deadline:
                    root.update(); time.sleep(.005)
            self.assertFalse(ui.model.frozen)
            self.assertEqual(ui.model.errors,0)
            self.assertEqual(len(ui.model.history),13)
            self.assertIn('long_cycles: 3',ui.summary.get('1.0','end'))
            self.assertEqual(ui.tabs.index('end'),3)
            ui.disconnect()
            self.assertEqual(termios.tcgetattr(slave),before)
            self.assertFalse(ui.model.live())
            ui.connect(); root.update()
            self.assertIsNone(ui.model.latest)
            self.assertIn('No compatible',ui.summary.get('1.0','end'))
            os.close(master); master=None
            for _ in range(10): root.update(); time.sleep(.02)
            self.assertIsNone(ui.port)
            ui.path.set('/dev/null'); ui.connect()
            self.assertIsNone(ui.port); self.assertTrue(ui.message)
            with tempfile.TemporaryDirectory() as d:
                path=Path(d)/'capture'; path.write_bytes(self.data)
                ui.load(path)
                self.assertEqual(ui.model.origin,'replay')
                self.assertEqual(ui.model.latest['starts'],3)
        finally:
            ui.close(); root.destroy()
            if master is not None: os.close(master)
            os.close(slave)

    def test_partial_disconnect_and_setup_failure(self):
        root=tk.Tk(); root.withdraw(); ui=app.Console(root)
        master,slave=pty.openpty(); before=termios.tcgetattr(slave)
        try:
            ui.model=app.Model('synthetic','live')
            ui.model.feed(self.data+b'CY1,S,123')
            ui.disconnect(); self.assertEqual(ui.model.errors,1)
            ui.disconnect(); self.assertEqual(ui.model.errors,1)
            with patch.object(app.termios,'tcflush',side_effect=termios.error('test')):
                with self.assertRaises(termios.error): app.Serial(os.ttyname(slave))
            self.assertEqual(termios.tcgetattr(slave),before)
        finally:
            ui.close(); root.destroy(); os.close(master); os.close(slave)

if __name__=='__main__': unittest.main()
