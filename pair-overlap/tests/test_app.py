# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
"""Real C records plus CRC-correct contradictory states and transitions."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from console import Model, frame, read_replay
from contract import FIELDS, validate, transition, eligible
ROOT=Path(__file__).resolve().parents[1]

class Evidence(unittest.TestCase):
    def model(self, mode=''):
        m=Model('synthetic C encoder','replay')
        m.feed(subprocess.check_output([str(ROOT/'firmware/build/fixture'),mode]))
        m.finish()
        self.assertFalse(m.errors)
        self.assertFalse(m.frozen)
        return m

    def test_real_dense_sparse_and_drain(self):
        m=self.model(); rows=list(m.history)
        self.assertEqual(rows[-1]['rounds'],1)
        self.assertEqual(rows[-1]['active'],0)
        for i,a in enumerate(rows):
            for b in rows[i+1:]:
                self.assertFalse(transition(a,b,b['now']-a['now']))
        self.assertIn(1,eligible(rows[3]))

    def test_finding(self):
        self.assertEqual(self.model('early').latest['faults'],1)

    def test_credit_cannot_disappear_or_appear(self):
        rows=list(self.model().history)
        a=rows[3] # zero released; one still has overlap credit
        b=dict(a,now=a['now']+100,observed=a['observed']+100,met1=0)
        validate(b) # Individually plausible but impossible from a.
        self.assertTrue(transition(a,b,100))
        a=b; b=dict(b,now=b['now']+100,observed=b['observed']+100,met1=1)
        self.assertTrue(transition(a,b,100))

    def test_renewal_without_partner_is_impossible(self):
        a=list(self.model().history)[3]
        b=dict(a,now=a['now']+100,observed=a['observed']+100,
               launched=a['launched']+1,completed=a['completed']+1,
               attempts=a['attempts']+2,rounds=a['rounds']+1,
               use1=a['use1']+1,met1=0)
        validate(b)
        self.assertFalse(transition(a,b,100)) # return credited one; reenter alone
        b['met1']=1
        self.assertTrue(transition(a,b,100)) # new lifetime cannot inherit credit

    def test_bad_frame_and_compatibility(self):
        m=self.model(); m.feed(b'PO1,S,0*0000\n'); self.assertEqual(m.errors,1)
        m.feed(frame('P',[3,1,5,4,2,1])); self.assertTrue(m.frozen)
        m=self.model(); s=dict(m.latest,met0=1)
        m.feed(frame('S',[s[k] for k in FIELDS])); self.assertEqual(m.errors,1)

    def test_partial_and_export(self):
        m=self.model(); m.feed(b'PO1,'); m.finish(); self.assertEqual(m.errors,1)
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'evidence.json'; m.export(p)
            self.assertEqual(p.stat().st_mode&0o777,0o600)
            with self.assertRaises(FileExistsError): m.export(p)
            fifo=Path(d)/'fifo'; os.mkfifo(fifo)
            with self.assertRaises(ValueError): read_replay(fifo)

    def test_live_freshness_requires_acquisition(self):
        source=list(self.model().history)[0]
        m=Model('synthetic clock','live'); m.connected=True
        with patch('console.time.monotonic',return_value=0):
            m.feed(frame('P',[3,1,5,4,1,1]))
            m.feed(frame('S',[source[k] for k in FIELDS]))
        for step in range(1,14):
            s=dict(source,now=source['now']+step*100,
                   observed=source['observed']+1)
            with patch('console.time.monotonic',return_value=step/10):
                m.feed(frame('S',[s[k] for k in FIELDS]))
                if step==1: self.assertFalse(m.live())
                if step==13: self.assertFalse(m.live())
        self.assertIn('Missing acquisition',m.frozen)

    def test_terminal_reason_requires_evidence(self):
        source=list(self.model().history)[0]
        for fault in (32,64):
            m=self.model()
            bad=dict(m.latest,now=m.latest['now']+100,halted=1,valid=0,faults=fault)
            m.feed(frame('S',[bad[k] for k in FIELDS]))
            self.assertEqual(m.errors,1)
            self.assertFalse(m.latest['halted'])
        exhausted=dict(source,observed=0xffffffff,halted=1,valid=0,faults=32)
        validate(exhausted)
        boot={key:0 for key in FIELDS}
        boot.update(halted=1,faults=64)
        validate(boot)

    def test_acquisition_equality_and_sparse_operation_cap(self):
        a=list(self.model().history)[0]
        b=dict(a,now=a['now']+100,observed=a['observed']+100)
        self.assertFalse(transition(a,b,100))
        b['observed']-=1
        self.assertIn('Missing acquisition',transition(a,b,100))
        b=dict(a,now=a['now']+1000,observed=a['observed']+1000,
               launched=8,completed=8,attempts=16,use0=4,use1=4,
               rounds=4,queued=4,peak=2)
        validate(b)
        self.assertIn('twelve hidden operations',transition(a,b,1000))

    def test_reset_and_halt_freeze(self):
        m=self.model(); m.feed(frame('B',[2]))
        self.assertIn('Boot after evidence',m.frozen)
        self.assertEqual(m.later_reset,2)
        m=self.model('early'); old=m.latest
        s=dict(old,now=old['now']+100,observed=old['observed']+1)
        m.feed(frame('S',[s[k] for k in FIELDS]))
        self.assertEqual(m.frozen,'Halted evidence changed')
        self.assertEqual(m.latest,old)

    def test_partial_resync_and_oversized_replay(self):
        m=self.model(); m.feed(b'PO1,S,123'+frame('P',[3,1,5,4,1,1]))
        self.assertEqual(m.errors,1); self.assertTrue(m.policy)
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'oversize'
            with p.open('wb') as f: f.truncate(2*1024*1024+1)
            with self.assertRaises(ValueError): read_replay(p)

if __name__=='__main__': unittest.main()
