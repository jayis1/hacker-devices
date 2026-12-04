/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#ifndef WF_ENGINE_H
#define WF_ENGINE_H
#include <stdbool.h>
#include <stdint.h>
#define WF_QUALIFY 3u
#define WF_ORPHAN 1u
#define WF_BARGE 2u
#define WF_COLLISION 4u
#define WF_GAP 8u
#define WF_EXHAUSTED 16u
#define WF_WATCHDOG 32u
/* Bit order: pending writer, writer ownership, reader 0, reader 1. */
typedef struct {
    uint32_t now, levels, valid, halted, faults;
    uint32_t gaps, missed, ready, observed;
    uint32_t starts, accepted, orphans, barges, collided;
    uint32_t writers, readers, overlaps, overlap_ticks, collision_active;
    uint32_t baselines, tx_fail;
    uint8_t candidates;
    uint8_t runs[4];
    bool started;
    bool exhausted;
} Ledger;
void ledger_init(Ledger *s);
void ledger_sample(Ledger *s, uint32_t now, uint8_t raw);
void ledger_halt(Ledger *s, uint32_t reason);
void ledger_tx_failure(Ledger *s);
bool ledger_valid(const Ledger *s);
#endif
