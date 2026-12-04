/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
#ifndef WC_ENGINE_H
#define WC_ENGINE_H
#include <stdbool.h>
#include <stdint.h>
#define WC_QUALIFY 3u
#define WC_LONG 100u
#define WC_CYCLE 1u
#define WC_PERSISTENT 2u
#define WC_GAP 8u
#define WC_EXHAUSTED 16u
#define WC_WATCHDOG 32u
/* A holds X, B holds Y, A waits for Y, B waits for X. */
typedef struct {
    uint32_t now, levels, valid, halted, faults;
    uint32_t gaps, missed, ready, observed;
    uint32_t starts, ends, abandoned, cycle_ticks;
    uint32_t run, maximum, long_cycles, active;
    uint32_t blocked_a, blocked_b, tx_fail;
    uint8_t candidates;
    uint8_t runs[4];
    bool started, exhausted;
} Ledger;
void ledger_init(Ledger *s);
void ledger_sample(Ledger *s, uint32_t now, uint8_t raw);
void ledger_halt(Ledger *s, uint32_t reason);
void ledger_tx_failure(Ledger *s);
bool ledger_valid(const Ledger *s);
#endif
