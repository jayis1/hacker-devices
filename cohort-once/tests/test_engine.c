/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
static void hold(Ledger *s, unsigned raw, unsigned n)
{
    while(n--) ledger_sample(s,s->now+1,(uint8_t)raw);
    assert(ledger_valid(s));
}
static void event(Ledger *s, unsigned tag, unsigned release)
{
    hold(s,tag,12); hold(s,tag|(release?8:4),6); hold(s,tag,6);
}
/* Independent oracle retains the admission word since the last empty pool.
 * It deliberately uses neither the firmware membership array nor a bit mask. */
typedef struct { unsigned word[4], length; bool live[4]; } Oracle;
static unsigned long paths;
static void walk(Ledger s, Oracle o, unsigned depth)
{
    for(unsigned i=0;i<4;i++) {
        bool seen=false;
        for(unsigned j=0;j<o.length;j++) seen |= o.word[j]==i;
        assert(!!(s.active&(1u<<i))==o.live[i]);
        assert(s.seen[i]==seen);
        assert(ledger_eligible(&s,i)==!seen);
    }
    char out[768]; assert(wire_status(out,sizeof out,&s)>0);
    ++paths;
    if(!depth) return;
    for(unsigned op=0;op<8;op++) {
        unsigned tag=op&3, fault=0;
        Oracle next=o;
        if(op<4) {
            if(o.live[tag]) fault=UQ_DUPLICATE;
            else {
                for(unsigned j=0;j<o.length;j++)
                    if(o.word[j]==tag) fault=UQ_REENTRY;
                if(!fault) { next.live[tag]=true; next.word[next.length++]=tag; }
            }
        } else {
            if(!o.live[tag]) fault=UQ_ORPHAN;
            else {
                next.live[tag]=false;
                if(!next.live[0]&&!next.live[1]&&!next.live[2]&&!next.live[3]) next.length=0;
            }
        }
        Ledger n=s; event(&n,tag,op>=4);
        assert(n.faults==fault);
        if(fault) { assert(n.active==s.active); assert(n.rejected==1); }
        else walk(n,next,depth-1);
    }
}
int main(void)
{
    Ledger s; ledger_init(&s); hold(&s,0,20);
    Oracle o={0}; walk(s,o,9);
    /* Fresh identities can join after return; an old vacancy cannot rejoin. */
    event(&s,0,0); event(&s,1,0); event(&s,0,1); event(&s,2,0);
    assert(!s.faults && s.seen[0] && s.active==6);
    event(&s,0,0); assert(s.faults==UQ_REENTRY);
    Ledger old=s; hold(&s,15,50); assert(s.active==old.active && s.launched==old.launched);
    ledger_init(&s); hold(&s,0,20);
    event(&s,3,0); event(&s,3,1); event(&s,3,0); event(&s,3,1);
    assert(!s.faults && s.rounds==2 && !s.seen[3]);
    ledger_init(&s); hold(&s,0,20); event(&s,0,0);
    ledger_sample(&s,s.now+2,0); assert(s.faults==UQ_GAP && ledger_valid(&s));
    ledger_init(&s); hold(&s,0,20); hold(&s,12,6);
    assert(s.faults==UQ_INTERFACE && s.rejected==2);
    /* Overflow on the final release must not clear current cohort history. */
    ledger_init(&s); hold(&s,0,20); event(&s,0,0);
    hold(&s,0,12); hold(&s,8,3); s.observed=UINT32_MAX; hold(&s,8,1);
    assert(s.faults==UQ_EXHAUSTED && s.active==1 && s.seen[0] && !s.completed);
    ledger_init(&s); s.now=UINT32_MAX-10; hold(&s,0,20);
    assert(!s.faults && s.now==9);
    char small[2]; assert(!wire_status(small,sizeof small,&s));
    assert(!wire_status(NULL,0,&s));
    s.seen[0]=1; assert(!ledger_valid(&s));
    ledger_init(&s); hold(&s,0,20); s.halted=1; s.valid=0; s.faults=UQ_EXHAUSTED;
    assert(!ledger_valid(&s)); s.observed=UINT32_MAX; assert(ledger_valid(&s));
    s.faults=UQ_WATCHDOG; assert(!ledger_valid(&s));
    ledger_init(&s); ledger_halt(&s,UQ_WATCHDOG); assert(ledger_valid(&s));
    printf("PASS: %lu independent oracle prefixes; fresh joins, reentry, drain, gap, overflow, wrap\n",paths);
}
