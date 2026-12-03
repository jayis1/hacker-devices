# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
"""Independent occupied-component oracle and legal sparse-history coverage."""
import unittest
from test_app import snapshot
from contract import eligible, intervals, validate, transition

def components(live):
    groups=[]
    for i,present in enumerate(live):
        if present:
            if i and live[i-1]: groups[-1].append(i)
            else: groups.append([i])
    return groups

def removable(live,tag):
    after=list(live); after[tag]=False
    return live[tag] and len(components(after))<=len(components(live))

class PolicyTests(unittest.TestCase):
    def test_all_occupied_sets(self):
        for mask in range(16):
            live=[bool(mask&(1<<i)) for i in range(4)]
            s=snapshot([(i,True) for i in range(4) if live[i]])
            validate(s)
            self.assertEqual(intervals(s),components(live))
            self.assertEqual(eligible(s),[i for i in range(4) if removable(live,i)])
    def test_every_legal_sparse_prefix(self):
        checked=0
        def visit(ops,live,history,left):
            nonlocal checked
            b=snapshot(ops); validate(b)
            for a in history:
                self.assertEqual(transition(a,b,b['now']-a['now']),'')
                checked+=1
            if not left: return
            for i in range(4):
                if live[i] and not removable(live,i): continue
                next_live=list(live); next_live[i]=not live[i]
                visit(ops+[(i,not live[i])],next_live,history+[b],left-1)
        visit([],[False]*4,[],6)
        self.assertGreater(checked,10000)
        print('sparse independent legal prefix pairs:',checked)
    def test_nonwrapping_endpoint_and_disconnected_runs(self):
        a=snapshot([(3,True),(0,True),(1,True)])
        b=snapshot([(3,True),(0,True),(1,True),(0,False)])
        self.assertEqual(transition(a,b,24),'')
        self.assertEqual(eligible(b),[1,3])
    def test_new_neighbor_revokes_eligibility(self):
        a=snapshot([(0,True),(1,True)])
        b=snapshot([(0,True),(1,True),(2,True)])
        self.assertIn(1,eligible(a)); self.assertNotIn(1,eligible(b))
        self.assertEqual(transition(a,b,24),'')

if __name__=='__main__': unittest.main()
