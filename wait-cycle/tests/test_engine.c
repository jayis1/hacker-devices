/* Author: jayis1. Synthetic tests, not physical measurements. */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
static void hold(Ledger *s, unsigned raw, unsigned ticks)
{
    while(ticks--) {
        ledger_sample(s,s->now+1,(uint8_t)raw);
        assert(ledger_valid(s));
    }
}
static void combinations(void)
{
    /* Independent wait-for adjacency oracle. A waits on B's held resource;
     * B waits on A's. A two-vertex cycle requires both directed edges. */
    for(unsigned before=0;before<16;++before)
        for(unsigned after=0;after<16;++after) {
            Ledger s; ledger_init(&s);
            hold(&s,before,8);
            hold(&s,after,8);
            bool edges[2][2]={{false,false},{false,false}};
            edges[0][1]=(after&4) && (after&2);
            edges[1][0]=(after&8) && (after&1);
            assert(s.active==(edges[0][1] && edges[1][0]));
            assert(s.ready && s.levels==after);
            assert(s.starts==s.ends+s.abandoned+s.active);
        }
}
static void histories(void)
{
    /* Literal reference sequence with three old-level observations then five
     * new-level observations per stable plateau. Count segments independently
     * of the implementation's state transitions, including repeated masks. */
    for(unsigned word=0;word<4096;++word) {
        Ledger s; ledger_init(&s);
        unsigned previous=0, starts=0, ends=0, ticks=0, run=0, maximum=0;
        bool last=false;
        for(unsigned position=0;position<3;++position) {
            unsigned raw=(word>>(4*position))&15;
            for(unsigned k=0;k<8;++k) {
                hold(&s,raw,1);
                if(position==0 && k<3) continue;
                unsigned mask=k<3?previous:raw;
                bool first=(mask&4) && (mask&2);
                bool second=(mask&8) && (mask&1);
                bool cycle=first && second;
                starts+=cycle && !last;
                ends+=last && !cycle;
                ticks+=cycle;
                run=cycle?run+1:0;
                if(run>maximum) maximum=run;
                last=cycle;
                assert(s.starts==starts && s.ends==ends);
                assert(s.cycle_ticks==ticks && s.run==run && s.maximum==maximum);
            }
            previous=raw;
        }
    }
}
static void boundaries(void)
{
    Ledger s; ledger_init(&s);
    hold(&s,15,4);
    assert(s.active && s.run==1 && s.starts==1);
    hold(&s,15,WC_LONG-2);
    assert(!s.long_cycles && s.run==WC_LONG-1);
    hold(&s,15,1);
    assert(s.long_cycles==1 && (s.faults&WC_PERSISTENT));
    hold(&s,15,10);
    assert(s.long_cycles==1);
    hold(&s,0,4);
    assert(!s.active && s.ends==1 && !s.run);
    hold(&s,15,4);
    assert(s.starts==2);
    ledger_sample(&s,s.now+5,15);
    assert(ledger_valid(&s) && s.abandoned==1 && s.gaps==1 && s.missed==4);
    assert(!s.active && !s.ready);
    hold(&s,15,3);
    assert(s.active && s.starts==3 && s.run==1);
    uint32_t covered=s.observed;
    ledger_sample(&s,s.now,0);
    assert(s.observed==covered);
}
static void chatter(void)
{
    Ledger s; ledger_init(&s);
    for(unsigned i=0;i<30;++i) hold(&s,6|(i&1),1);
    assert(s.blocked_a>0 && !s.ready && !s.starts);
    hold(&s,15,8);
    uint32_t starts=s.starts;
    hold(&s,14,1); hold(&s,15,1);
    assert(s.starts==starts); /* rejected glitch retains qualified cycle */
}
static void overflow(void)
{
    Ledger s; ledger_init(&s); hold(&s,0,8);
    s.observed=UINT32_MAX-1;
    hold(&s,0,1); assert(!s.halted && s.observed==UINT32_MAX);
    hold(&s,0,1); assert(s.halted && (s.faults&WC_EXHAUSTED));
    char out[768]; assert(wire_status(out,sizeof out,&s));
    ledger_init(&s); hold(&s,15,8);
    s.observed=UINT32_MAX;
    hold(&s,15,1);
    assert(s.halted && s.abandoned==1 && !s.active);
    assert(s.starts==s.ends+s.abandoned);
    assert(wire_status(out,sizeof out,&s));
    ledger_init(&s); ledger_halt(&s,WC_WATCHDOG);
    assert(ledger_valid(&s));
}
static void wrap_and_encoding(void)
{
    Ledger s; ledger_init(&s); s.now=UINT32_MAX-3;
    hold(&s,15,8); assert(!s.gaps && s.active);
    char out[768];
    assert(wire_status(out,sizeof out,&s));
    assert(!wire_status(out,5,&s));
    assert(!wire_status(NULL,sizeof out,&s));
    ++s.ends; assert(!ledger_valid(&s));
    assert(!wire_status(out,sizeof out,&s));
}
int main(void)
{
    combinations(); histories(); boundaries(); chatter(); overflow(); wrap_and_encoding();
    puts("engine: 256 transitions, 4096 histories, threshold, gap, chatter, exhaustion, wrap passed");
}
