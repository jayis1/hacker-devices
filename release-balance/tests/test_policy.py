# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
"""Independent release-ticket oracle, sparse prefixes and boundary regressions."""
import itertools
import unittest
from test_app import snapshot, stream
from console import Model
from contract import eligible, released, validate, transition

class ReleasePolicyTests(unittest.TestCase):
    def test_release_history_cube(self):
        for tickets in itertools.product(range(3),repeat=4):
            for mask in range(16):
                s={'active':mask,**{'use'+str(i):tickets[i]+bool(mask&(1<<i)) for i in range(4)}}
                live=[i for i in range(4) if mask&(1<<i)]
                want=[i for i in live if all(tickets[i]<=tickets[j] for j in live)]
                self.assertEqual(eligible(s),want)
                self.assertEqual([released(s,i) for i in range(4)],list(tickets))

    def test_every_legal_sparse_prefix(self):
        checked=0
        def visit(ops,live,tickets,history,left):
            nonlocal checked
            b=snapshot(ops); validate(b)
            for a in history:
                self.assertEqual(transition(a,b,b['now']-a['now']),'')
                checked+=1
            if not left: return
            for i in range(4):
                occupied=list(live); counts=list(tickets)
                if not live[i]:
                    occupied[i]=True; alloc=True
                elif all(not live[j] or tickets[i]<=tickets[j] for j in range(4)):
                    occupied[i]=False; counts[i]+=1; alloc=False
                else:
                    continue
                visit(ops+[(i,alloc)],occupied,counts,history+[b],left-1)
        visit([], [False]*4,[0]*4,[],6)
        self.assertGreater(checked,10000)
        print('sparse independent legal prefix pairs:',checked)

    def test_one_tied_release_allowed_two_hidden_releases_rejected(self):
        ops=[(3,True),(0,True)]
        a=snapshot(ops)
        b=snapshot(ops+[(0,False),(0,True)])
        self.assertEqual(transition(a,b,48),'')
        c=snapshot(ops+[(0,False),(0,True),(0,False),(0,True)])
        validate(c)
        self.assertIn('less-released',transition(a,c,96))
        m=Model('synthetic impossible renewal','replay'); m.feed(stream(a,c))
        self.assertTrue(m.frozen)

    def test_lower_numeric_peer_blocks_higher_return(self):
        ops=[(3,True),(3,False),(3,True),(0,True)]
        a=snapshot(ops); b=snapshot(ops+[(3,False)])
        validate(a); validate(b)
        self.assertIn('less-released',transition(a,b,24))

    def test_vacant_history_not_compared(self):
        ops=[(0,True),(0,False)]*4
        a=snapshot(ops); b=snapshot(ops+[(0,True),(0,False)])
        validate(b); self.assertEqual(transition(a,b,48),'')

    def test_higher_total_incumbent_permits_catchup(self):
        ops=[(3,True),(3,False)]*3+[(3,True),(0,True)]
        a=snapshot(ops)
        b=snapshot(ops+[(0,False),(0,True)]*4)
        validate(b); self.assertEqual(transition(a,b,192),'')
        c=snapshot(ops+[(0,False),(0,True)]*5)
        validate(c); self.assertIn('less-released',transition(a,c,240))

if __name__=='__main__': unittest.main()
