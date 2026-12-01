/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

/**
 * @file bk48xx_hal.h
 * Hardware abstraction shared by the BK4819 and BK4829 reference drivers.
 *
 * The application fills a bk48xx_hal_t. When `xfer` is non-NULL the drivers use it for every
 * register access; otherwise they bit-bang the three-wire bus with the pin callbacks
 * (framing in bk48xx_bus.c, from docs/common/serial-bus.md).
 */
#ifndef BK48XX_HAL_H
#define BK48XX_HAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Status codes returned by the drivers (0 = success, negative = failure). */
#define BK48XX_OK 0
#define BK48XX_EBUS -1     /**< bus / HAL transfer error */
#define BK48XX_EINVAL -2   /**< argument out of range */
#define BK48XX_ETIMEOUT -3 /**< polled condition did not occur in time */

typedef struct bk48xx_hal {
    void *user; /**< passed back to every callback */

    /* Transaction level (hardware SPI, DMA, simulators). Optional.
     * Performs one complete register access: for writes, sends *data to reg;
     * for reads, stores the 16-bit register value in *data.
     * Returns 0 on success, negative on bus error. */
    int (*xfer)(void *user, uint8_t reg, uint16_t *data, bool read);

    /* Pin level (bit-bang). Required when xfer == NULL. */
    void (*scn_set)(void *user, bool level); /* chip select, active low */
    void (*scl_set)(void *user, bool level);
    void (*sda_set)(void *user, bool level);
    bool (*sda_get)(void *user);
    void (*sda_dir)(void *user, bool output); /* true = MCU drives SDA */

    /* Required in both modes (settling delays in sequences). */
    void (*delay_us)(void *user, uint32_t us);
} bk48xx_hal_t;

/** Delay helper: no-op when the HAL has no delay callback. */
static inline void bk48xx_delay_us(const bk48xx_hal_t *hal, uint32_t us) {
    if (hal->delay_us != NULL) {
        hal->delay_us(hal->user, us);
    }
}

/** Millisecond delay built on delay_us (1000 us chunks, no overflow for any uint32_t). */
static inline void bk48xx_delay_ms(const bk48xx_hal_t *hal, uint32_t ms) {
    while (ms-- != 0u) {
        bk48xx_delay_us(hal, 1000u);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* BK48XX_HAL_H */
