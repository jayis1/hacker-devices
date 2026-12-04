/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#include "engine.h"
#include <limits.h>
#include <string.h>
/* All acquisition counters are speculative until the sample commits. */
static void add(Ledger *s, uint32_t *p)
{
    if (*p == UINT32_MAX)
        s->exhausted = true;
    else
        ++*p;
}
static void invalidate(Ledger *s)
{
    s->valid = 0;
    s->ready = 0;
    memset(s->runs, 0, sizeof s->runs);
}
static void abandon(Ledger *s)
{
    /* Conservation guarantees headroom: active implies abandoned < starts. */
    if (s->active)
        ++s->abandoned;
    s->active = 0;
    s->run = 0;
}
void ledger_init(Ledger *s)
{
    memset(s, 0, sizeof *s);
}
void ledger_halt(Ledger *s, uint32_t reason)
{
    if (s->halted)
        return;
    abandon(s);
    invalidate(s);
    s->halted = 1;
    s->faults |= reason;
}
void ledger_tx_failure(Ledger *s)
{
    if (s->tx_fail < UINT32_MAX)
        ++s->tx_fail;
}
/* Retained qualified levels are deliberate. A rejected raw glitch is not a
 * measured cycle break; the evidence is qualified observations, not raw dwell. */
static void qualify(Ledger *s, uint8_t raw)
{
    for (unsigned i = 0; i < 4; ++i) {
        uint8_t mask = (uint8_t)(1u << i);
        if (!s->started || (raw & mask) != (s->candidates & mask)) {
            s->candidates = (s->candidates & (uint8_t)~mask) | (raw & mask);
            s->runs[i] = 0;
        } else if (s->runs[i] < WC_QUALIFY) {
            ++s->runs[i];
        }
        if (s->runs[i] == WC_QUALIFY) {
            s->valid |= mask;
            s->levels = (s->levels & ~(uint32_t)mask) | (raw & mask);
        }
    }
}
static bool edge(const Ledger *s, uint32_t mask)
{
    return (s->valid & s->levels & mask) == mask;
}
static void cycle_observation(Ledger *s)
{
    if (!s->active) {
        add(s, &s->starts);
        s->active = 1;
        s->run = 0;
    }
    add(s, &s->cycle_ticks);
    add(s, &s->run);
    if (s->run > s->maximum)
        s->maximum = s->run;
    s->faults |= WC_CYCLE;
    /* Count a long segment exactly once, at the inclusive observation limit.
     * This is not a liveness deadline and does not prove permanent deadlock. */
    if (s->run == WC_LONG) {
        add(s, &s->long_cycles);
        s->faults |= WC_PERSISTENT;
    }
}
static void observe(Ledger *s)
{
    /* The pairs are independent: chatter on HOLD_A must not hide A -> B. */
    bool a_to_b = edge(s, 6u);
    bool b_to_a = edge(s, 9u);
    if (a_to_b)
        add(s, &s->blocked_a);
    if (b_to_a)
        add(s, &s->blocked_b);
    s->ready = s->valid == 15u;
    if (!s->ready)
        return;
    add(s, &s->observed);
    if (a_to_b && b_to_a) {
        cycle_observation(s);
    } else if (s->active) {
        add(s, &s->ends);
        s->active = 0;
        s->run = 0;
    }
}
static void tick(Ledger *s, uint32_t now, uint8_t raw)
{
    uint32_t delta = now - s->now;
    if (s->started && delta != 1u) {
        add(s, &s->gaps);
        if (UINT32_MAX - s->missed < delta - 1u)
            s->exhausted = true;
        else
            s->missed += delta - 1u;
        abandon(s);
        invalidate(s);
        s->faults |= WC_GAP;
        s->started = false;
    }
    s->now = now;
    qualify(s, raw);
    s->started = true;
    observe(s);
}
void ledger_sample(Ledger *s, uint32_t now, uint8_t raw)
{
    if (s->started && now == s->now)
        return;
    if (s->halted) {
        s->now = now;
        return;
    }
    Ledger next = *s;
    tick(&next, now, raw & 15u);
    if (next.exhausted) {
        /* Roll back semantic updates, then abandon the prior active segment
         * once. A failed sample cannot publish half of two directed edges. */
        s->now = now;
        ledger_halt(s, WC_EXHAUSTED);
    } else {
        *s = next;
    }
}
static bool valid_flags(const Ledger *s)
{
    if (s->levels > 15u || s->valid > 15u || (s->faults & ~59u))
        return false;
    if (s->ready > 1u || s->halted > 1u || s->active > 1u)
        return false;
    if (!!s->halted != !!(s->faults & (WC_EXHAUSTED | WC_WATCHDOG)))
        return false;
    if (s->halted && (s->valid || s->ready || s->active || s->run))
        return false;
    if (!s->halted && s->ready != (s->valid == 15u))
        return false;
    if (!s->halted && s->active != (s->valid == 15u && s->levels == 15u))
        return false;
    if (!!s->starts != !!(s->faults & WC_CYCLE))
        return false;
    if (!!s->long_cycles != !!(s->faults & WC_PERSISTENT))
        return false;
    if (!!s->gaps != !!(s->faults & WC_GAP))
        return false;
    return true;
}
static bool valid_counts(const Ledger *s)
{
    uint64_t closed = (uint64_t)s->ends + s->abandoned;
    if (closed + s->active != s->starts)
        return false;
    if (s->cycle_ticks > s->observed || s->starts > s->cycle_ticks)
        return false;
    if (s->cycle_ticks > s->blocked_a || s->cycle_ticks > s->blocked_b)
        return false;
    if (!!s->run != !!s->active || s->run > s->maximum)
        return false;
    if (!!s->maximum != !!s->starts || s->maximum > s->cycle_ticks)
        return false;
    if (s->starts && (uint64_t)s->maximum + s->starts - 1u > s->cycle_ticks)
        return false;
    if ((uint64_t)s->maximum * s->starts < s->cycle_ticks)
        return false;
    if (s->long_cycles > s->starts)
        return false;
    if ((uint64_t)s->long_cycles * WC_LONG > s->cycle_ticks)
        return false;
    if (!!s->long_cycles != (s->maximum >= WC_LONG))
        return false;
    if (s->missed < s->gaps || (!s->gaps && s->missed))
        return false;
    if ((uint64_t)s->abandoned > (uint64_t)s->gaps + s->halted)
        return false;
    return true;
}
bool ledger_valid(const Ledger *s)
{
    if (!s)
        return false;
    if (!valid_flags(s))
        return false;
    if (!valid_counts(s))
        return false;
    return true;
}
