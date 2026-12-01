/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

#include "bk48xx_bus.h"

/* Delay per clock phase. Datasheet minimum is 25 ns; every working firmware in the KB used
 * 1-5 us per phase (100-500 kHz). 1 us also satisfies the read turnaround tNXT >= 1 us. */
#ifndef BK48XX_BUS_PHASE_US
#define BK48XX_BUS_PHASE_US 1u
#endif

static bool pins_ok(const bk48xx_hal_t *hal) {
    return hal->scn_set != NULL && hal->scl_set != NULL && hal->sda_set != NULL &&
           hal->sda_get != NULL && hal->sda_dir != NULL;
}

static void phase(const bk48xx_hal_t *hal) {
    bk48xx_delay_us(hal, BK48XX_BUS_PHASE_US);
}

/* Clock one bit out: data set while SCK low, chip latches on the rising edge. */
static void put_bit(const bk48xx_hal_t *hal, bool bit) {
    hal->sda_set(hal->user, bit);
    phase(hal);
    hal->scl_set(hal->user, true);
    phase(hal);
    hal->scl_set(hal->user, false);
}

static void put_bits(const bk48xx_hal_t *hal, uint16_t v, unsigned n) {
    while (n-- != 0u) {
        put_bit(hal, ((v >> n) & 1u) != 0u);
    }
}

/* Start: SCK low first, then SCN low (all K5-style drivers lower SCK before SCN). */
static void begin(const bk48xx_hal_t *hal) {
    hal->sda_dir(hal->user, true);
    hal->scl_set(hal->user, false);
    hal->scn_set(hal->user, true);
    phase(hal);
    hal->scn_set(hal->user, false);
    phase(hal);
}

/* Stop: SCN high, then return the bus to its idle state (all lines high, SDA driven). */
static void end(const bk48xx_hal_t *hal) {
    phase(hal);
    hal->scn_set(hal->user, true);
    hal->scl_set(hal->user, true);
    hal->sda_dir(hal->user, true);
    hal->sda_set(hal->user, true);
    phase(hal);
}

/**
 * Bit-banged register write.
 * KB: docs/common/serial-bus.md (Frame format, Write sequence). Confidence: MULTI.
 */
static void bitbang_write(const bk48xx_hal_t *hal, uint8_t reg, uint16_t val) {
    begin(hal);
    put_bits(hal, (uint16_t)(reg & 0x7Fu), 8); /* R/W = 0, A6..A0 */
    put_bits(hal, val, 16);
    end(hal);
}

/**
 * Bit-banged register read.
 * After the last address bit's falling edge the MCU releases SDATA; the chip drives D15 from
 * that edge. Data is sampled just after each SCK rising edge ("sample late" style, which
 * tolerates slow SDATA traces; KB: Read sequence and SDATA turnaround, RT-950 note).
 * The first rising edge is delayed >= 1 us after the falling edge (tNXT).
 * KB: docs/common/serial-bus.md. Confidence: DS (tNXT) / MULTI (framing).
 */
static uint16_t bitbang_read(const bk48xx_hal_t *hal, uint8_t reg) {
    uint16_t v = 0;
    unsigned i;

    begin(hal);
    put_bits(hal, (uint16_t)(0x80u | (reg & 0x7Fu)), 8); /* R/W = 1, A6..A0 */
    hal->sda_dir(hal->user, false);
    phase(hal); /* >= 1 us tNXT with the default phase time */
    for (i = 0; i < 16u; i++) {
        hal->scl_set(hal->user, true);
        phase(hal);
        v = (uint16_t)((v << 1) | (hal->sda_get(hal->user) ? 1u : 0u));
        hal->scl_set(hal->user, false);
        phase(hal);
    }
    end(hal);
    return v;
}

int bk48xx_bus_write(const bk48xx_hal_t *hal, uint8_t reg, uint16_t val) {
    if (hal == NULL) {
        return BK48XX_EINVAL;
    }
    if (hal->xfer != NULL) {
        return hal->xfer(hal->user, (uint8_t)(reg & 0x7Fu), &val, false) < 0 ? BK48XX_EBUS
                                                                             : BK48XX_OK;
    }
    if (!pins_ok(hal)) {
        return BK48XX_EINVAL;
    }
    bitbang_write(hal, reg, val);
    return BK48XX_OK;
}

int bk48xx_bus_read(const bk48xx_hal_t *hal, uint8_t reg, uint16_t *val) {
    if (hal == NULL || val == NULL) {
        return BK48XX_EINVAL;
    }
    if (hal->xfer != NULL) {
        uint16_t v = 0;
        if (hal->xfer(hal->user, (uint8_t)(reg & 0x7Fu), &v, true) < 0) {
            return BK48XX_EBUS;
        }
        *val = v;
        return BK48XX_OK;
    }
    if (!pins_ok(hal)) {
        return BK48XX_EINVAL;
    }
    *val = bitbang_read(hal, reg);
    return BK48XX_OK;
}
