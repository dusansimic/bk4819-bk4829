/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/**
 * Mock HAL for host tests.
 *
 * mock_init_xfer(): transaction-level mock (hal.xfer set).
 * mock_init_pins(): pin-level mock (hal.xfer NULL); decodes the waveform into register
 *                   accesses per docs/common/serial-bus.md and flags protocol violations.
 * Both feed the same register model, write log, scripted reads and delay log.
 */
#ifndef MOCK_BUS_H
#define MOCK_BUS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bk48xx_hal.h"

#define MOCK_NREGS 128
#define MOCK_LOG_MAX 1024
#define MOCK_QUEUE_MAX 16
#define MOCK_VIOL_MAX 8

typedef struct {
    uint8_t reg;
    uint16_t val;
} mock_rw_t;

typedef struct mock {
    bk48xx_hal_t hal; /* pass &m->hal to the driver; hal.user == m */

    uint16_t regs[MOCK_NREGS];

    mock_rw_t wlog[MOCK_LOG_MAX]; /* writes in order */
    size_t nwrites;
    mock_rw_t rlog[MOCK_LOG_MAX]; /* reads in order (value returned) */
    size_t nreads_log;

    uint16_t rq[MOCK_NREGS][MOCK_QUEUE_MAX]; /* scripted read values, per register */
    uint8_t rq_head[MOCK_NREGS];
    uint8_t rq_len[MOCK_NREGS];

    uint64_t delay_us_total; /* accumulated delay_us */
    uint32_t delay_calls;
    uint32_t n_write_calls, n_read_calls;
    int xfer_fail; /* when nonzero, xfer returns this (negative) status without effect */

    /* Extra results a golden dispatcher may publish (list or named values). */
    long long out_list[8];
    size_t out_n;
    const char *out_key[4];
    long long out_val[4];
    size_t out_nkeys;

    /* pin-level decoder state */
    bool pin_mode;
    bool scn, scl, sda_out, sda_is_out;
    bool in_frame;
    bool scl_was_high_in_frame;
    unsigned rising, falling; /* clock edges seen in the current frame */
    uint8_t addr_byte;
    uint16_t data;
    uint16_t read_val;
    uint64_t t_last_fall8; /* delay_us_total at the falling edge of the 8th clock */
    bool turnaround_checked;
    uint32_t frames; /* completed frames */
    uint32_t violations;
    char viol_msg[MOCK_VIOL_MAX][96];
} mock_t;

void mock_init_xfer(mock_t *m);
void mock_init_pins(mock_t *m);
/** Clear model, logs, queues, counters (keeps the mode). */
void mock_reset(mock_t *m);
/** Queue a value returned by the next unqueued read of `reg` (falls back to the model). */
void mock_script_read(mock_t *m, uint8_t reg, uint16_t val);
/** True if the write log equals the given sequence exactly. */
bool mock_wlog_equals(const mock_t *m, const mock_rw_t *exp, size_t n);

#endif
