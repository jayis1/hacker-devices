/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#include "engine.h"
#include <limits.h>
#include <string.h>

/* A whole sample commits or none of its counters do. */
static void add(Ledger *s, uint32_t *value)
{
    if (*value == UINT32_MAX)
        s->exhausted = true;
    else
        ++*value;
}
static void forget(Ledger *s)
{
    s->valid = 0;
    s->ready = 0;
    s->collision_active = 0;
    memset(s->runs, 0, sizeof s->runs);
}
void ledger_init(Ledger *s)
{
    memset(s, 0, sizeof *s);
}
void ledger_halt(Ledger *s, uint32_t reason)
{
    if (s->halted)
        return;
    forget(s);
    s->halted = 1;
    s->faults |= reason;
}
void ledger_tx_failure(Ledger *s)
{
    if (s->tx_fail < UINT32_MAX)
        ++s->tx_fail;
}
/* Inputs qualify independently; pending-writer chatter cannot hide overlap.
 * Retain old accepted levels until each replacement completes qualification. */
static void qualify(Ledger *s, uint8_t raw)
{
    for (unsigned i = 0; i < 4; ++i) {
        uint8_t mask = (uint8_t)(1u << i);
        if (!s->started || (raw & mask) != (s->candidates & mask)) {
            s->candidates = (s->candidates & (uint8_t)~mask) | (raw & mask);
            s->runs[i] = 0;
        } else if (s->runs[i] < WF_QUALIFY) {
            ++s->runs[i];
        }
        if (s->runs[i] == WF_QUALIFY) {
            s->valid |= mask;
            s->levels = (s->levels & ~(uint32_t)mask) | (raw & mask);
        }
    }
}
static bool conflicting(const Ledger *s)
{
    /* Only the writer and an asserted reader need qualification here. */
    return (s->valid & s->levels & 2u) && (s->valid & s->levels & 12u);
}
static void overlap(Ledger *s)
{
    bool both = conflicting(s);
    if (both) {
        if (!s->collision_active)
            add(s, &s->overlaps);
        add(s, &s->overlap_ticks);
        s->faults |= WF_COLLISION;
    }
    s->collision_active = both;
}
static void admit(Ledger *s, unsigned bit, uint32_t previous)
{
    bool writer = bit == 1u;
    uint32_t incompatible = writer ? 12u : 2u;
    add(s, &s->starts);
    if (writer)
        add(s, &s->writers);
    else
        add(s, &s->readers);
    /* A direct writer/reader exchange does not establish a neutral interval.
     * Two new readers, however, may share without any peer exclusion. */
    if ((previous | s->levels) & incompatible) {
        add(s, &s->collided);
        s->faults |= WF_COLLISION;
        return;
    }
    if (writer && (!(previous & 1u) || !(s->levels & 1u))) {
        add(s, &s->orphans);
        s->faults |= WF_ORPHAN;
        return;
    }
    /* Demand fences fresh readers only. Existing readers are not preempted.
     * Demand arriving or withdrawing at this edge still fences admission. */
    if (!writer && ((previous | s->levels) & 1u)) {
        add(s, &s->barges);
        s->faults |= WF_BARGE;
        return;
    }
    add(s, &s->accepted);
}
static void observe(Ledger *s, uint32_t previous)
{
    overlap(s);
    if (s->valid != 15u)
        return;
    add(s, &s->observed);
    if (!s->ready) {
        /* Held ownership at attachment is not a newly observed admission. */
        if (!(s->levels & 14u)) {
            s->ready = 1;
            add(s, &s->baselines);
        }
        return;
    }
    uint32_t rising = s->levels & ~previous & 14u;
    for (unsigned bit = 1; bit < 4; ++bit) {
        if (rising & (1u << bit))
            admit(s, bit, previous);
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
        s->faults |= WF_GAP;
        forget(s);
        s->started = false;
    }
    uint32_t previous = s->levels;
    s->now = now;
    qualify(s, raw);
    s->started = true;
    observe(s, previous);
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
        s->now = now;
        ledger_halt(s, WF_EXHAUSTED);
    } else {
        *s = next;
    }
}
/* Necessary evidence conditions, not authentication or complete reachability. */
static bool valid_flags(const Ledger *s)
{
    if (s->levels > 15u || s->valid > 15u || s->faults > 63u)
        return false;
    if (s->ready > 1u || s->halted > 1u || s->collision_active > 1u)
        return false;
    if (!!s->halted != !!(s->faults & (WF_EXHAUSTED | WF_WATCHDOG)))
        return false;
    if (s->halted && (s->ready || s->valid || s->collision_active))
        return false;
    if (s->ready && (s->valid != 15u || !s->baselines))
        return false;
    if (!s->halted && !!s->collision_active != conflicting(s))
        return false;
    if (!!s->orphans != !!(s->faults & WF_ORPHAN))
        return false;
    if (!!s->barges != !!(s->faults & WF_BARGE))
        return false;
    if (!!(s->collided || s->overlaps) != !!(s->faults & WF_COLLISION))
        return false;
    if (!!s->gaps != !!(s->faults & WF_GAP))
        return false;
    return true;
}
static bool valid_counts(const Ledger *s)
{
    uint64_t classes = (uint64_t)s->accepted + s->orphans;
    classes += (uint64_t)s->barges + s->collided;
    if (classes != s->starts)
        return false;
    if ((uint64_t)s->writers + s->readers != s->starts)
        return false;
    if (s->barges > s->readers || s->orphans > s->writers)
        return false;
    if (s->overlaps > s->overlap_ticks)
        return false;
    if (!!s->overlaps != !!s->overlap_ticks)
        return false;
    if (s->collision_active && !s->overlaps)
        return false;
    if (s->baselines > s->observed)
        return false;
    if ((uint64_t)s->baselines > (uint64_t)s->gaps + 1u)
        return false;
    if (s->starts && !s->baselines)
        return false;
    if ((uint64_t)s->starts > 3ull * s->observed)
        return false;
    if (s->missed < s->gaps || (!s->gaps && s->missed))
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
