/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
/* Oracle keeps interval endpoints, never production-style overlap credits. */
static void hold(Ledger *s, unsigned raw, unsigned n)
{
    while(n--) ledger_sample(s,s->now+1,(uint8_t)raw);
    assert(ledger_valid(s));
}
static void event(Ledger *s, unsigned tag, unsigned release)
{
    hold(s,tag,12); hold(s,tag|(release?8:4),6); hold(s,tag,6);
}
static unsigned long paths;
typedef struct {
    unsigned clock, start[4], end[4];
    bool live[4];
} Intervals;
static bool overlap(const Intervals *o, unsigned tag)
{
    unsigned peer = tag ^ 1u;
    return o->live[tag] && (o->live[peer] || o->end[peer] > o->start[tag]);
}
static void walk(Ledger s, Intervals o, unsigned depth)
{
    for(unsigned i=0;i<4;i++) {
        assert(!!(s.active&(1u<<i))==o.live[i]);
        assert(s.met[i]==overlap(&o,i));
    }
    char out[768]; assert(wire_status(out,sizeof out,&s)>0);
    ++paths;
    if(!depth) return;
    for(unsigned op=0;op<8;op++) {
        unsigned tag=op&3, fault=0;
        Intervals next=o;
        ++next.clock;
        if(op<4) {
            if(o.live[tag]) fault=UQ_DUPLICATE;
            else {
                next.live[tag]=true;
                next.start[tag]=next.clock;
            }
        } else {
            if(!o.live[tag]) fault=UQ_ORPHAN;
            else if(!overlap(&o,tag)) fault=UQ_EARLY;
            else { next.live[tag]=false; next.end[tag]=next.clock; }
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
    Intervals oracle={0};
    walk(s,oracle,9);
    /* Partner departure does not revoke earned credit. Full drain resets it. */
    event(&s,0,0); event(&s,1,0); event(&s,0,1);
    assert(ledger_eligible(&s,1)); event(&s,1,1);
    assert(s.rounds==1 && !s.active && !s.met[0] && !s.met[1]);
    event(&s,0,0); event(&s,2,0); event(&s,3,0); event(&s,0,1);
    assert(s.faults==UQ_EARLY); /* Wrong pair cannot supply proof. */
    Ledger frozen=s; hold(&s,15,50);
    assert(s.completed==frozen.completed && s.active==frozen.active);
    ledger_init(&s); hold(&s,0,20); event(&s,0,0);
    ledger_sample(&s,s.now+2,0); assert(s.faults==UQ_GAP && ledger_valid(&s));
    ledger_init(&s); hold(&s,0,20); hold(&s,12,6);
    assert(s.faults==UQ_INTERFACE && s.rejected==2);
    ledger_init(&s); hold(&s,0,20); s.observed=UINT32_MAX;
    hold(&s,0,1); assert(s.faults==UQ_EXHAUSTED);
    /* Exhaust on the partner's qualification endpoint: speculative overlap
       must not leak into the retained incumbent lifetime. */
    ledger_init(&s); hold(&s,0,20); event(&s,0,0);
    hold(&s,1,12); hold(&s,5,3);
    s.observed=UINT32_MAX;
    hold(&s,5,1);
    assert(s.faults==UQ_EXHAUSTED && s.active==1 && s.launched==1);
    assert(!s.met[0] && !s.met[1] && !s.uses[1]);
    /* Renewal while the old peer remains resident earns new lifetime credit. */
    ledger_init(&s); hold(&s,0,20);
    event(&s,0,0); event(&s,1,0); event(&s,0,1); event(&s,0,0);
    event(&s,1,1); assert(ledger_eligible(&s,0)); event(&s,0,1);
    assert(!s.faults && s.rounds==1 && s.uses[0]==2 && !s.active);
    ledger_init(&s); s.now=UINT32_MAX-10; hold(&s,0,20);
    assert(!s.faults && s.now==9);
    char small[2]; assert(!wire_status(small,sizeof small,&s));
    assert(!wire_status(NULL,0,&s));
    s.met[0]=1; assert(!ledger_valid(&s));
    ledger_init(&s); hold(&s,0,20);
    s.halted=1; s.valid=0; s.faults=UQ_EXHAUSTED;
    assert(!ledger_valid(&s));
    s.observed=UINT32_MAX; assert(ledger_valid(&s));
    s.faults=UQ_WATCHDOG; assert(!ledger_valid(&s));
    ledger_init(&s); ledger_halt(&s,UQ_WATCHDOG); assert(ledger_valid(&s));
    printf("PASS: %lu independent oracle prefixes; drain, wrong pair, gap, overflow, wrap, wire bounds\n",paths);
    return 0;
}
