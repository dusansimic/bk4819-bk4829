/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
#include "mock_bus.h"

#include <stdio.h>
#include <string.h>

/* ---- shared register model ------------------------------------------------------------ */

static void viol(mock_t *m, const char *msg) {
    if (m->violations < MOCK_VIOL_MAX) {
        snprintf(m->viol_msg[m->violations], sizeof m->viol_msg[0], "%s", msg);
    }
    m->violations++;
}

static void model_write(mock_t *m, uint8_t reg, uint16_t val) {
    reg &= 0x7Fu;
    m->regs[reg] = val;
    if (m->nwrites < MOCK_LOG_MAX) {
        m->wlog[m->nwrites].reg = reg;
        m->wlog[m->nwrites].val = val;
    }
    m->nwrites++;
    m->n_write_calls++;
}

static uint16_t model_read(mock_t *m, uint8_t reg) {
    uint16_t v;
    reg &= 0x7Fu;
    if (m->rq_len[reg] != 0u) {
        v = m->rq[reg][m->rq_head[reg]];
        m->rq_head[reg] = (uint8_t)((m->rq_head[reg] + 1u) % MOCK_QUEUE_MAX);
        m->rq_len[reg]--;
    } else {
        v = m->regs[reg];
    }
    if (m->nreads_log < MOCK_LOG_MAX) {
        m->rlog[m->nreads_log].reg = reg;
        m->rlog[m->nreads_log].val = v;
    }
    m->nreads_log++;
    m->n_read_calls++;
    return v;
}

void mock_script_read(mock_t *m, uint8_t reg, uint16_t val) {
    reg &= 0x7Fu;
    if (m->rq_len[reg] < MOCK_QUEUE_MAX) {
        m->rq[reg][(m->rq_head[reg] + m->rq_len[reg]) % MOCK_QUEUE_MAX] = val;
        m->rq_len[reg]++;
    }
}

bool mock_wlog_equals(const mock_t *m, const mock_rw_t *exp, size_t n) {
    size_t i;
    if (m->nwrites != n || n > MOCK_LOG_MAX) {
        return false;
    }
    for (i = 0; i < n; i++) {
        if (m->wlog[i].reg != exp[i].reg || m->wlog[i].val != exp[i].val) {
            return false;
        }
    }
    return true;
}

/* ---- transaction-level callbacks ------------------------------------------------------- */

static int mock_xfer(void *user, uint8_t reg, uint16_t *data, bool read) {
    mock_t *m = (mock_t *)user;
    if (m->xfer_fail != 0) {
        return m->xfer_fail;
    }
    if (reg > 0x7Fu) {
        viol(m, "xfer: register address above 0x7F");
    }
    if (read) {
        *data = model_read(m, reg);
    } else {
        model_write(m, reg, *data);
    }
    return 0;
}

static void mock_delay(void *user, uint32_t us) {
    mock_t *m = (mock_t *)user;
    m->delay_us_total += us;
    m->delay_calls++;
}

/* ---- pin-level decoder (docs/common/serial-bus.md) ------------------------------------- */
/* Frame: SCN low; 8 address clocks (R/W, A6..A0), 16 data clocks (D15..D0), SCN high.
 * The chip latches SDATA on SCK rising; on reads it drives D15 from the falling edge of the
 * 8th clock and changes the output on each following falling edge. tNXT >= 1 us between that
 * falling edge and the next rising edge. Idle: SCN high. */

static bool chip_bit(const mock_t *m) {
    /* Output bit seen by the MCU: data bit 15 - (falling edges after the 8th). */
    unsigned n = m->falling >= 8u ? m->falling - 8u : 0u;
    return n < 16u ? ((m->read_val >> (15u - n)) & 1u) != 0u : false;
}

static bool is_read_frame(const mock_t *m) {
    return (m->addr_byte & 0x80u) != 0u;
}

static void pin_scn(void *user, bool level) {
    mock_t *m = (mock_t *)user;
    if (!level && m->scn) { /* falling: start frame */
        if (m->in_frame) {
            viol(m, "SCN fell inside a frame");
        }
        if (!m->sda_is_out) {
            viol(m, "SCN fell while SDA is released");
        }
        m->in_frame = true;
        m->rising = m->falling = 0;
        m->addr_byte = 0;
        m->data = 0;
        m->read_val = 0;
        m->turnaround_checked = false;
    } else if (level && !m->scn && m->in_frame) { /* rising: end frame */
        if (m->rising != 24u || m->falling < 23u) {
            char buf[96];
            snprintf(buf, sizeof buf, "frame has %u rising/%u falling clocks, expected 24",
                     m->rising, m->falling);
            viol(m, buf);
        } else if (!is_read_frame(m)) {
            model_write(m, m->addr_byte & 0x7Fu, m->data);
        }
        m->in_frame = false;
        m->frames++;
    }
    m->scn = level;
}

static void pin_scl(void *user, bool level) {
    mock_t *m = (mock_t *)user;
    if (level == m->scl) {
        return;
    }
    m->scl = level;
    if (!m->in_frame) {
        return; /* clock activity outside a frame is ignored by the chip */
    }
    if (level) { /* rising: chip latches */
        unsigned k = m->rising;
        if (k >= 24u) {
            viol(m, "more than 24 clock pulses in one frame");
            m->rising++;
            return;
        }
        if (k >= 8u && is_read_frame(m)) {
            if (m->sda_is_out) {
                viol(m, "MCU still drives SDA during read data phase");
            }
            if (!m->turnaround_checked) {
                m->turnaround_checked = true;
                if (m->delay_us_total - m->t_last_fall8 < 1u) {
                    viol(m, "tNXT: < 1 us between 8th falling edge and next rising edge");
                }
            }
        } else if (!m->sda_is_out) {
            viol(m, "SDA released during address/write phase");
        }
        if (k < 8u) {
            m->addr_byte = (uint8_t)((m->addr_byte << 1) | (m->sda_out ? 1u : 0u));
        } else if (!is_read_frame(m)) {
            m->data = (uint16_t)((m->data << 1) | (m->sda_out ? 1u : 0u));
        }
        m->rising++;
    } else { /* falling */
        m->falling++;
        if (m->falling == 8u) {
            m->t_last_fall8 = m->delay_us_total;
            if (is_read_frame(m)) {
                m->read_val = model_read(m, m->addr_byte & 0x7Fu);
            }
        }
    }
}

static void pin_sda_set(void *user, bool level) {
    mock_t *m = (mock_t *)user;
    if (m->in_frame && m->scl && m->sda_is_out && level != m->sda_out) {
        viol(m, "SDA changed while SCK high");
    }
    m->sda_out = level;
}

static bool pin_sda_get(void *user) {
    mock_t *m = (mock_t *)user;
    if (m->sda_is_out) {
        viol(m, "sda_get while MCU drives SDA");
        return m->sda_out;
    }
    if (m->in_frame && is_read_frame(m) && m->falling >= 8u) {
        return chip_bit(m);
    }
    return true; /* released bus floats high (pull-up) */
}

static void pin_sda_dir(void *user, bool output) {
    mock_t *m = (mock_t *)user;
    if (m->in_frame && m->scl && output != m->sda_is_out) {
        viol(m, "SDA direction changed while SCK high");
    }
    m->sda_is_out = output;
}

/* ---- init / reset ------------------------------------------------------------------------ */

void mock_reset(mock_t *m) {
    bool pm = m->pin_mode;
    memset(m, 0, sizeof *m);
    m->pin_mode = pm;
    m->hal.user = m;
    m->hal.delay_us = mock_delay;
    if (pm) {
        m->hal.xfer = NULL;
        m->hal.scn_set = pin_scn;
        m->hal.scl_set = pin_scl;
        m->hal.sda_set = pin_sda_set;
        m->hal.sda_get = pin_sda_get;
        m->hal.sda_dir = pin_sda_dir;
        m->scn = true; /* idle: all lines high, MCU drives SDA */
        m->scl = true;
        m->sda_out = true;
        m->sda_is_out = true;
    } else {
        m->hal.xfer = mock_xfer;
    }
}

void mock_init_xfer(mock_t *m) {
    m->pin_mode = false;
    mock_reset(m);
}

void mock_init_pins(mock_t *m) {
    m->pin_mode = true;
    mock_reset(m);
}
