# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
"""C encoder integration and checksum-valid impossible evidence regressions."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from console import Model, frame, read_replay
from contract import FIELDS, POLICY, validate, transition, eligible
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
        rows=list(self.model().history)
        self.assertEqual(rows[-1]['rounds'],2)
        self.assertEqual(rows[-1]['active'],0)
        for i,a in enumerate(rows):
            for b in rows[i+1:]:
                self.assertFalse(transition(a,b,b['now']-a['now']))
        self.assertEqual(eligible(rows[3]),[2,3])
        self.assertEqual(eligible(rows[6]),[0,1,2,3])

    def test_reentry_finding(self):
        m=self.model('reentry')
        self.assertEqual(m.latest['faults'],1)
        self.assertEqual(m.latest['active'],6)
        self.assertEqual(m.latest['seen0'],1)

    def test_crc_valid_cohort_history_cannot_disappear(self):
        a=list(self.model().history)[3]
        # Supply a prior completed cohort so the endpoint bound alone permits
        # forgetting zero; the sparse path still must reject it.
        a=dict(a,rounds=1,launched=a['launched']+1,completed=a['completed']+1,
               attempts=a['attempts']+2,use3=1)
        validate(a)
        b=dict(a,now=a['now']+100,observed=a['observed']+100,seen0=0)
        validate(b)
        m=Model('negative fixture','replay'); m.feed(frame('P',POLICY))
        m.feed(frame('S',[a[k] for k in FIELDS]))
        m.feed(frame('S',[b[k] for k in FIELDS]))
        self.assertIn('No cohort-once',m.frozen)
        self.assertEqual(m.latest,a)

    def test_hidden_renewal_behind_continuous_incumbent(self):
        a=list(self.model().history)[3]
        # A closed historical cohort supplies numerical headroom, but the
        # continuous resident one prevents a new boundary in this interval.
        a=dict(a,rounds=1,launched=3,completed=2,attempts=5,use3=1)
        validate(a)
        b=dict(a,now=a['now']+100,observed=a['observed']+100,
               launched=4,completed=3,attempts=7,queued=2,use0=2)
        validate(b)
        self.assertIn('No cohort-once',transition(a,b,100))
        # Let incumbent one leave: a fresh cohort can legitimately reuse zero.
        b=dict(b,active=0,depth=0,completed=4,attempts=8,rounds=3,queued=1,
               seen0=0,seen1=0)
        validate(b)
        self.assertFalse(transition(a,b,100))

    def test_bad_frame_and_compatibility(self):
        m=self.model(); m.feed(b'CO1,S,0*0000\n'); self.assertEqual(m.errors,1)
        m.feed(frame('P',[3,1,5,4,2,1])); self.assertTrue(m.frozen)
        m=self.model(); s=dict(m.latest,seen0=1)
        m.feed(frame('S',[s[k] for k in FIELDS])); self.assertEqual(m.errors,1)

    def test_partial_and_export(self):
        m=self.model(); m.feed(b'CO1,'); m.finish(); self.assertEqual(m.errors,1)
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'evidence.json'; m.export(p)
            self.assertEqual(p.stat().st_mode&0o777,0o600)
            with self.assertRaises(FileExistsError): m.export(p)
            fifo=Path(d)/'fifo'; os.mkfifo(fifo)
            with self.assertRaises(ValueError): read_replay(fifo)

    def test_live_requires_advancing_acquisition(self):
        source=list(self.model().history)[0]
        m=Model('synthetic clock','live'); m.connected=True
        with patch('console.time.monotonic',return_value=0):
            m.feed(frame('P',POLICY)); m.feed(frame('S',[source[k] for k in FIELDS]))
        for step in range(1,14):
            s=dict(source,now=source['now']+step*100,observed=source['observed']+1)
            with patch('console.time.monotonic',return_value=step/10):
                m.feed(frame('S',[s[k] for k in FIELDS])); self.assertFalse(m.live())
        self.assertIn('Missing acquisition',m.frozen)

    def test_terminal_reason_requires_evidence(self):
        for fault in (32,64):
            m=self.model()
            bad=dict(m.latest,now=m.latest['now']+100,halted=1,valid=0,faults=fault)
            m.feed(frame('S',[bad[k] for k in FIELDS]))
            self.assertEqual(m.errors,1); self.assertFalse(m.latest['halted'])

    def test_acquisition_equality_and_search_cap(self):
        a=list(self.model().history)[0]
        b=dict(a,now=a['now']+100,observed=a['observed']+100)
        self.assertFalse(transition(a,b,100))
        b['observed']-=1; self.assertIn('Missing acquisition',transition(a,b,100))
        b=dict(a,now=a['now']+1000,observed=a['observed']+1000,
               launched=8,completed=8,attempts=16,use0=8,rounds=8,peak=1)
        validate(b); self.assertIn('twelve hidden operations',transition(a,b,1000))

    def test_reset_and_halt_freeze(self):
        m=self.model(); m.feed(frame('B',[2]))
        self.assertIn('Boot after evidence',m.frozen); self.assertEqual(m.later_reset,2)
        m=self.model('reentry'); old=m.latest
        s=dict(old,now=old['now']+100,observed=old['observed']+1)
        m.feed(frame('S',[s[k] for k in FIELDS]))
        self.assertEqual(m.frozen,'Halted evidence changed'); self.assertEqual(m.latest,old)

    def test_partial_resync_and_oversized_replay(self):
        m=self.model(); m.feed(b'CO1,S,123'+frame('P',POLICY))
        self.assertEqual(m.errors,1); self.assertTrue(m.policy)
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'oversize'
            with p.open('wb') as f: f.truncate(2*1024*1024+1)
            with self.assertRaises(ValueError): read_replay(p)

if __name__=='__main__': unittest.main()
