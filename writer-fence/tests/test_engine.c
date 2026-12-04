/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
static uint32_t clock_tick;
static void hold(Ledger *s, unsigned raw, unsigned ticks)
{
    while (ticks--) {
        ledger_sample(s, ++clock_tick, raw);
        assert(ledger_valid(s));
    }
}
static void baseline(Ledger *s)
{
    ledger_init(s); clock_tick=0; hold(s,0,8);
    assert(s->ready && !s->starts);
}
/* Independent event oracle: enumerate previous/incoming stable ownership sets.
 * Readers can share. A writer must not overlap any reader across an edge.
 * Writer demand fences only new readers, not continuing ownership. */
static void all_edges(void)
{
    for (unsigned before=0;before<16;++before) {
        for (unsigned after=0;after<16;++after) {
            Ledger s; baseline(&s); hold(&s,before,8);
            uint32_t starts=s.starts,good=s.accepted,orphan=s.orphans;
            uint32_t barges=s.barges,collided=s.collided;
            uint32_t readers=s.readers,writers=s.writers;
            unsigned rises=after & ~before;
            for (unsigned bit=1;bit<4;++bit) {
                unsigned mask=1u<<bit;
                if (!(rises&mask)) continue;
                ++starts;
                if (bit==1) ++writers; else ++readers;
                bool conflict=bit==1 ? !!((before|after)&12u) : !!((before|after)&2u);
                if (conflict) ++collided;
                else if (bit==1 && (!(before&1u)||!(after&1u))) ++orphan;
                else if (bit!=1 && ((before|after)&1u)) ++barges;
                else ++good;
            }
            hold(&s,after,8);
            assert(s.starts==starts && s.accepted==good && s.orphans==orphan);
            assert(s.barges==barges && s.collided==collided);
            assert(s.readers==readers && s.writers==writers);
        }
    }
}
static void scenarios(void)
{
    Ledger s; baseline(&s);
    hold(&s,4,8); hold(&s,12,8); /* two legitimate readers */
    assert(s.accepted==2 && !s.overlaps);
    hold(&s,13,8); /* writer arrives; incumbents may finish */
    assert(!s.barges && s.starts==2);
    hold(&s,9,8); hold(&s,13,8); /* fresh reader zero barges */
    assert(s.barges==1 && s.readers==3);
    hold(&s,1,8); hold(&s,3,8); /* drained writer */
    assert(s.writers==1 && s.accepted==3);
    hold(&s,2,8); assert(s.orphans==0); /* no preemption on withdrawal */
    baseline(&s); hold(&s,2,8); assert(s.orphans==1);
    baseline(&s); hold(&s,14,8);
    assert(s.collided==3 && s.overlaps==1 && s.starts==3);
    hold(&s,12,8); assert(!s.collision_active); /* shared readers not collision */
    baseline(&s); hold(&s,1,8); hold(&s,4,8);
    assert(s.barges==1); /* simultaneous request withdrawal */
    baseline(&s); hold(&s,5,8); assert(s.barges==1); /* request arrival tie */
}
static void continuity(void)
{
    Ledger s; baseline(&s); hold(&s,4,8);
    ledger_sample(&s,clock_tick+3,4); clock_tick+=3;
    assert(s.gaps==1 && s.missed==2 && !s.ready && ledger_valid(&s));
    hold(&s,4,8); assert(s.starts==1 && !s.ready);
    hold(&s,0,8); assert(s.ready && s.baselines==2);
    hold(&s,4,8); assert(s.starts==2);
    ledger_init(&s); clock_tick=0; /* no prior baseline */
    for(unsigned i=0;i<20;++i) hold(&s,14u|(i&1u),1);
    assert(s.overlaps==1 && !s.ready); /* unrelated request chatter */
    baseline(&s); Ledger old=s;
    ledger_sample(&s,s.now,15); assert(!memcmp(&s,&old,sizeof s));
    ledger_init(&s); clock_tick=UINT32_MAX-6; hold(&s,0,12);
    assert(!s.gaps && s.ready);
    baseline(&s); s.observed=UINT32_MAX;
    ledger_sample(&s,++clock_tick,0);
    assert(s.halted && (s.faults&WF_EXHAUSTED) && ledger_valid(&s));
    old=s; hold(&s,15,8); old.now=s.now;
    assert(!memcmp(&s,&old,sizeof s));
}
static void serialization(void)
{
    Ledger s; baseline(&s); char out[768];
    assert(wire_status(out,sizeof out,&s)>0);
    assert(!wire_status(out,1,&s));
    assert(!wire_status(NULL,sizeof out,&s));
    s.barges=1; assert(!ledger_valid(&s));
    assert(!wire_status(out,sizeof out,&s));
    assert(wire_policy(out,sizeof out)>0 && !memcmp(out,"WF1,P,3,1,2,1",12));
    assert(wire_boot(out,sizeof out,42)>0);
}
int main(void)
{
    all_edges(); scenarios(); continuity(); serialization();
    puts("engine: 256 ownership edges, sharing, fencing, ties, continuity, exhaustion, wire passed");
}
