/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

/**
 * @file bk48xx_bus.h
 * Chip-neutral register access for the BK4819 and BK4829 three-wire bus.
 *
 * KB: docs/common/serial-bus.md. Both chips use the same frame (SCN low, 8 address clocks
 * R/W + A6..A0, 16 data clocks D15..D0 MSB first, SCN high; R/W = 1 is read), so no chip
 * parameter is needed (BK4829 "opposite polarity" claim is conflict C001; the
 * driver follows the BK4819 convention for both).
 */
#ifndef BK48XX_BUS_H
#define BK48XX_BUS_H

#include "bk48xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Read a 16-bit register. Uses hal->xfer when set, else bit-bangs.
 * @param reg 7-bit register address (bit 7 is ignored/masked).
 * @return BK48XX_OK, BK48XX_EBUS (xfer failed), BK48XX_EINVAL (NULL argument or missing pin
 *         callbacks).
 *
 * KB: docs/common/serial-bus.md (Frame format, Read sequence and SDATA turnaround).
 * Confidence: DS (frame, tNXT), MULTI (R/W polarity). Conflict: C001.
 */
int bk48xx_bus_read(const bk48xx_hal_t *hal, uint8_t reg, uint16_t *val);

/** Write a 16-bit register. Same return codes as bk48xx_bus_read.
 * KB: docs/common/serial-bus.md (Write sequence). Confidence: DS (frame), MULTI (polarity). */
int bk48xx_bus_write(const bk48xx_hal_t *hal, uint8_t reg, uint16_t val);

#ifdef __cplusplus
}
#endif

#endif /* BK48XX_BUS_H */
