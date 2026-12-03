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
/* Independent oracle counts connected occupied components by a linear walk.
 * It does not duplicate the firmware's local-neighbor predicate. */
static unsigned components(const bool live[4])
{
    unsigned n=0;
    bool inside=false;
    for (unsigned i=0;i<4;i++) {
        if (live[i] && !inside) n++;
        inside=live[i];
    }
    return n;
}
static bool removable(const bool live[4], unsigned tag)
{
    bool next[4]; memcpy(next,live,sizeof next); next[tag]=false;
    return live[tag] && components(next)<=components(live);
}
static void enumerate(Ledger state, const bool live[4], unsigned depth)
{
    if (!depth || state.halted) return;
    for (unsigned action=0;action<8;action++) {
        Ledger next=state;
        bool expected[4]; memcpy(expected,live,sizeof expected);
        unsigned tag=action%4, reason=0;
        if (action<4) {
            if(live[tag]) reason=4;
            else expected[tag]=true;
        } else {
            if(!live[tag]) reason=2;
            else if(!removable(live,tag)) reason=1;
            else expected[tag]=false;
        }
        clock_ms=next.now; op(&next,tag,action<4);
        assert(next.faults==reason);
        for(unsigned j=0;j<4;j++)
            assert(!!(next.active&(1u<<j))==expected[j]);
        words++; enumerate(next,expected,depth-1);
    }
}
int main(void)
{
    Ledger s;
    start(&s); op(&s,0,true); op(&s,1,true); op(&s,2,true);
    op(&s,1,false); assert(s.faults==UQ_SPLIT && s.active==7);
    /* Both ends may retire; history and numeric priority are irrelevant. */
    start(&s); op(&s,2,true); op(&s,1,true); op(&s,0,true);
    op(&s,0,false); op(&s,1,false); op(&s,2,false);
    assert(!s.halted && s.rounds==1);
    /* Disconnected runs are legal; zero and three are not adjacent. */
    start(&s); op(&s,3,true); op(&s,0,true); op(&s,1,true);
    op(&s,0,false); assert(!s.halted && s.active==10);
    /* Adding a neighbor revokes prior release eligibility. */
    op(&s,2,true); assert(!ledger_eligible(&s,2));
    op(&s,3,false); assert(ledger_eligible(&s,2));
    for(unsigned mask=0;mask<16;mask++) {
        bool live[4]; ledger_init(&s); s.active=mask;
        for(unsigned i=0;i<4;i++) live[i]=!!(mask&(1u<<i));
        for(unsigned tag=0;tag<4;tag++)
            assert(ledger_eligible(&s,tag)==removable(live,tag));
    }
    start(&s); const bool empty[4]={false,false,false,false};
    enumerate(s,empty,8);
    start(&s);
    for(unsigned i=0;i<10;i++) { op(&s,1,true); op(&s,1,false); }
    assert(!s.halted && s.completed==10);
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
    s.halted=1; s.valid=0; s.faults=UQ_SPLIT; s.rejected=1; s.attempts++;
    assert(!ledger_valid(&s));
    printf("engine: %u independent component-count transitions PASS\n",words);
}
