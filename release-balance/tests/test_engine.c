/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
static uint32_t clock_ms;
static unsigned words;
static void hold(Ledger *s, unsigned raw, unsigned n)
{
    while (n--) {
        ledger_sample(s, ++clock_ms, raw);
        assert(ledger_valid(s));
    }
}
static void start(Ledger *s)
{
    clock_ms=0; ledger_init(s); hold(s,0,20);
}
static void op(Ledger *s,unsigned tag,bool alloc)
{
    hold(s,tag,12); hold(s,tag|(alloc?4u:8u),6); hold(s,tag,6);
}
/* Independent oracle retains actual release tickets, not admission counters.
 * An identity is eligible iff no currently live peer has fewer tickets. */
static void enumerate(Ledger state, const bool live[4], const unsigned tickets[4], unsigned depth)
{
    if (!depth || state.halted) return;
    for (unsigned action=0;action<8;action++) {
        Ledger next=state;
        bool expected[4]; memcpy(expected,live,sizeof expected);
        unsigned counts[4]; memcpy(counts,tickets,sizeof counts);
        unsigned tag=action%4, reason=0;
        if (action<4) {
            if(live[tag]) reason=4;
            else expected[tag]=true;
        } else {
            if(!live[tag]) reason=2;
            else {
                for(unsigned j=0;j<4;j++)
                    if(live[j] && tickets[j]<tickets[tag]) reason=1;
                if(!reason) { expected[tag]=false; counts[tag]++; }
            }
        }
        clock_ms=next.now; op(&next,tag,action<4);
        assert(next.faults==reason);
        for(unsigned j=0;j<4;j++) {
            assert(!!(next.active&(1u<<j))==expected[j]);
            assert(next.uses[j]-(unsigned)expected[j]==counts[j]);
        }
        words++; enumerate(next,expected,counts,depth-1);
    }
}
int main(void)
{
    Ledger s;
    /* Equal first-release counts allow every identity, not only max rank. */
    start(&s); op(&s,3,true); op(&s,0,true); op(&s,0,false);
    assert(!s.halted && s.active==8);
    op(&s,0,true); op(&s,0,false);
    assert(s.faults==1 && s.active==9 && s.completed==1);
    /* Once the peer actually returns, eligibility can change. */
    start(&s); op(&s,3,true); op(&s,0,true); op(&s,0,false);
    op(&s,0,true); op(&s,3,false); op(&s,0,false);
    assert(!s.halted && s.completed==3);
    /* Vacant never-used identities must not block a sole live identity. */
    start(&s);
    for(unsigned i=0;i<8;i++) { op(&s,2,true); op(&s,2,false); }
    assert(!s.halted && s.completed==8);
    /* Drain preserves history; numeric order has no special meaning. */
    op(&s,2,true); op(&s,1,true); op(&s,2,false);
    assert(s.faults==1 && s.completed==8);
    start(&s); const bool empty[4]={false,false,false,false};
    const unsigned zero[4]={0,0,0,0}; enumerate(s,empty,zero,8);
    /* Every occupancy and a cube of independent release histories. */
    for(unsigned code=0;code<81;code++) for(unsigned mask=0;mask<16;mask++) {
        ledger_init(&s); s.active=mask;
        unsigned n=code, tickets[4];
        for(unsigned i=0;i<4;i++) {
            tickets[i]=n%3; n/=3;
            s.uses[i]=tickets[i]+!!(mask&(1u<<i));
        }
        for(unsigned tag=0;tag<4;tag++) {
            bool allowed=!!(mask&(1u<<tag));
            for(unsigned j=0;j<4;j++)
                if((mask&(1u<<j)) && tickets[j]<tickets[tag]) allowed=false;
            assert(ledger_eligible(&s,tag)==allowed);
        }
    }
    start(&s); op(&s,2,true); op(&s,2,true); assert(s.faults==4);
    start(&s); op(&s,0,false); assert(s.faults==2);
    start(&s); hold(&s,12,6); assert(s.faults==8 && s.rejected==2);
    start(&s); ledger_sample(&s,s.now+2,0); assert(s.faults==16 && ledger_valid(&s));
    Ledger frozen=s; clock_ms=s.now; hold(&s,15,20); frozen.now=s.now;
    assert(!memcmp(&s,&frozen,sizeof s));
    start(&s); hold(&s,4,3); s.observed=UINT32_MAX; hold(&s,4,1);
    assert(s.faults==32 && !s.attempts && !s.stamp[0]);
    start(&s); hold(&s,4,3); hold(&s,12,1); assert(s.faults==8);
    start(&s); hold(&s,4,3); hold(&s,5,1); assert(s.faults==8);
    start(&s); Ledger old=s; ledger_sample(&s,s.now,15); assert(!memcmp(&s,&old,sizeof s));
    s.now=UINT32_MAX; clock_ms=UINT32_MAX; hold(&s,0,1); assert(!s.halted);
    char out[768]; assert(wire_status(out,sizeof out,&s));
    assert(!wire_status(out,3,&s) && !wire_status(NULL,100,&s));
    start(&s); op(&s,0,true); s.stamp[0]=0; assert(!ledger_valid(&s));
    start(&s); op(&s,0,true);
    s.halted=1; s.valid=0; s.faults=UQ_BIAS; s.rejected=1; s.attempts++;
    assert(!ledger_valid(&s)); /* Sole resident cannot be biased. */
    printf("engine: %u independent release-ticket oracle transitions PASS\n",words);
}
