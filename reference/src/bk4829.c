/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

/**
 * @file bk4829.c
 * BK4829 reference driver. Built from docs/bk4829 (all pages) and the BK4819 pages that
 * docs/bk4829/diff-vs-bk4819.md says apply. See bk4829.h for the API and PROVENANCE.md
 * for the function to KB page map.
 */
#include "bk4829.h"

#include "bk48xx_bus.h"

#define TRY(x)                                                                                     \
    do {                                                                                           \
        int rc_ = (x);                                                                             \
        if (rc_ != BK48XX_OK) {                                                                    \
            return rc_;                                                                            \
        }                                                                                          \
    } while (0)

#define U16(x) ((uint16_t)(x))
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
    uint8_t reg;
    uint16_t val;
} reg_write_t;

/* ----------------------------------------------------------------------------------------
 * Internal helpers
 * -------------------------------------------------------------------------------------- */

/* Saturate a 64-bit word value to 16 bits (a wrapped tone/CTCSS word would be a wrong tone). */
static uint16_t sat16(uint64_t v) {
    return v > 0xFFFFu ? 0xFFFFu : (uint16_t)v;
}

static int rd(bk4829_t *dev, uint8_t reg, uint16_t *val) {
    if (dev == NULL || val == NULL) {
        return BK48XX_EINVAL;
    }
    return bk48xx_bus_read(dev->hal, reg, val);
}

static int wr(bk4829_t *dev, uint8_t reg, uint16_t val) {
    if (dev == NULL) {
        return BK48XX_EINVAL;
    }
    return bk48xx_bus_write(dev->hal, reg, val);
}

static int rmw(bk4829_t *dev, uint8_t reg, uint16_t mask, uint16_t val) {
    uint16_t v;
    TRY(rd(dev, reg, &v));
    v = U16((v & U16(~mask)) | (val & mask));
    return wr(dev, reg, v);
}

static int wr_table(bk4829_t *dev, const reg_write_t *t, size_t n) {
    for (size_t i = 0; i < n; i++) {
        TRY(wr(dev, t[i].reg, t[i].val));
    }
    return BK48XX_OK;
}

/* ----------------------------------------------------------------------------------------
 * Context, raw access, identity, power
 * -------------------------------------------------------------------------------------- */

int bk4829_attach(bk4829_t *dev, const bk48xx_hal_t *hal) {
    if (dev == NULL || hal == NULL) {
        return BK48XX_EINVAL;
    }
    dev->hal = hal;
    return BK48XX_OK;
}

int bk4829_read_reg(bk4829_t *dev, uint8_t reg, uint16_t *val) {
    return rd(dev, reg, val);
}
int bk4829_write_reg(bk4829_t *dev, uint8_t reg, uint16_t val) {
    return wr(dev, reg, val);
}
int bk4829_modify_reg(bk4829_t *dev, uint8_t reg, uint16_t mask, uint16_t val) {
    return rmw(dev, reg, mask, val);
}

int bk4829_read_chip_id(bk4829_t *dev, uint16_t *id) {
    return rd(dev, BK4829_REG_00, id);
}

int bk4829_probe(bk4829_t *dev) {
    uint16_t id;
    TRY(bk4829_read_chip_id(dev, &id));
    return id == BK4829_CHIP_ID ? BK48XX_OK : BK48XX_EINVAL;
}

int bk4829_reset(bk4829_t *dev) {
    TRY(wr(dev, BK4829_REG_00, BK4829_REG_00_SOFT_RESET_MASK));
    return wr(dev, BK4829_REG_00, 0x0000u);
}

/* DTMF / SelCall detection coefficients, REG_09 index = position. */
static const uint8_t k_dtmf_coeff[16] = {0x6F, 0x6B, 0x67, 0x62, 0x50, 0x47, 0x3A, 0x2C,
                                         0x41, 0x37, 0x25, 0x17, 0xE4, 0xCB, 0xB5, 0x9F};

/* K1 / K5v3 / K10 Pro stock table, sequences/init.md section 2, steps 2-4. */
static const reg_write_t k_init_k1_a[] = {
    {BK4829_REG_37, 0x9D1Fu}, {BK4829_REG_36, 0x0022u}, {BK4829_REG_10, 0x0318u},
    {BK4829_REG_11, 0x033Au}, {BK4829_REG_12, 0x03DBu}, {BK4829_REG_13, 0x03DFu},
    {BK4829_REG_14, 0x0210u}, {BK4829_REG_49, 0x2AB2u}, {BK4829_REG_7B, 0x73DCu},
    {BK4829_REG_7D, 0xE920u}, {BK4829_REG_48, 0x33A8u}, {BK4829_REG_40, 0x3516u},
};
/* After the REG_09 table (steps 6-10). REG_19 = 0x1041 as in stock; the vendor reset 0x9041
 * (mic AGC off) is the alternative (conflicts.md C019). */
static const reg_write_t k_init_k1_b[] = {
    {BK4829_REG_1C, 0x07C0u}, {BK4829_REG_1D, 0xE555u}, {BK4829_REG_1E, 0x4C58u},
    {BK4829_REG_1F, 0xC65Au}, {BK4829_REG_3E, 0x94C6u}, {BK4829_REG_73, 0x4691u},
    {BK4829_REG_77, 0x88EFu}, {BK4829_REG_19, 0x1041u}, {BK4829_REG_28, 0x0B40u},
    {BK4829_REG_29, 0xAA00u}, {BK4829_REG_2A, 0x6600u}, {BK4829_REG_2C, 0x1822u},
    {BK4829_REG_2F, 0x9890u}, {BK4829_REG_53, 0x2028u}, {BK4829_REG_7E, 0x303Eu},
    {BK4829_REG_46, 0x600Au}, {BK4829_REG_4A, 0x5430u}, {BK4829_REG_07, 0x61CEu},
    {BK4829_REG_33, 0x9000u}, {BK4829_REG_3F, 0x0000u},
};

/* RT-950 Pro stock table, sequences/init.md section 3, up to the REG_40 read-modify-write. */
static const reg_write_t k_init_rt950_a[] = {
    {BK4829_REG_37, 0x9D1Fu}, {BK4829_REG_13, 0x03DFu}, {BK4829_REG_12, 0x03DBu},
    {BK4829_REG_11, 0x033Au}, {BK4829_REG_10, 0x0318u}, {BK4829_REG_14, 0x0210u},
    {BK4829_REG_49, 0x2AB2u}, {BK4829_REG_7B, 0x73DCu}, {BK4829_REG_1C, 0x07C0u},
    {BK4829_REG_1D, 0xE555u}, {BK4829_REG_1E, 0x4C58u}, {BK4829_REG_1F, 0x865Au},
    {BK4829_REG_3E, 0x94C6u}, {BK4829_REG_3F, 0x07FEu}, {BK4829_REG_25, 0xC1BAu},
    {BK4829_REG_3A, 0x9A7Cu}, {BK4829_REG_19, 0x1041u}, {BK4829_REG_28, 0x0B40u},
    {BK4829_REG_29, 0xAA00u}, {BK4829_REG_2A, 0x6600u}, {BK4829_REG_2C, 0x0022u},
    {BK4829_REG_2F, 0x9890u}, {BK4829_REG_53, 0x2028u}, {BK4829_REG_7E, 0x303Eu},
    {BK4829_REG_46, 0x6050u}, {BK4829_REG_4A, 0x5430u}, {BK4829_REG_48, 0xB3BFu},
    {BK4829_REG_49, 0x2AB2u}, {BK4829_REG_4A, 0x5430u}, {BK4829_REG_4D, 0xA004u},
    {BK4829_REG_4E, 0x3815u}, {BK4829_REG_4F, 0x3F3Bu}, {BK4829_REG_77, 0xCCEFu},
    {BK4829_REG_7E, 0x303Eu},
};
static const reg_write_t k_init_rt950_b[] = {
    {BK4829_REG_7D, 0xE912u}, {BK4829_REG_48, 0xB3FFu}, {BK4829_REG_74, 0xDF22u},
    {BK4829_REG_44, 0x91C1u}, {BK4829_REG_45, 0x3040u}, {BK4829_REG_75, 0xE61Cu},
    {BK4829_REG_54, 0x91C1u}, {BK4829_REG_55, 0x3040u}, {BK4829_REG_47, 0x6042u},
};

int bk4829_dtmf_load_coefficients(bk4829_t *dev) {
    for (unsigned i = 0; i < 16u; i++) {
        TRY(wr(dev, BK4829_REG_09, U16((i << 12) | k_dtmf_coeff[i])));
    }
    return BK48XX_OK;
}

/*
 * Stock register tables. Default recommendation: the K1 table (MULTI between the annotated
 * K1 decompile, the K1 driver and K10 Pro stock). The RT-950 table is the second family.
 * The K10 Pro difference (REG_30 = 0 after reset, REG_3F before REG_33 = 0x8000) is not
 * implemented. REG_1F, REG_2C, REG_77, REG_48, REG_46 differ between families as listed in
 * sequences/init.md section 5.
 */
int bk4829_init(bk4829_t *dev, bk4829_init_variant_t variant) {
    TRY(bk4829_reset(dev));
    if (variant == BK4829_INIT_K1) {
        TRY(wr_table(dev, k_init_k1_a, ARRAY_LEN(k_init_k1_a)));
        TRY(bk4829_dtmf_load_coefficients(dev));
        return wr_table(dev, k_init_k1_b, ARRAY_LEN(k_init_k1_b));
    }
    if (variant == BK4829_INIT_RT950) {
        TRY(wr_table(dev, k_init_rt950_a, ARRAY_LEN(k_init_rt950_a)));
        /* REG_40: keep bits 15:12, low 12 bits 0x4D2. */
        TRY(rmw(dev, BK4829_REG_40, 0x0FFFu, 0x04D2u));
        return wr_table(dev, k_init_rt950_b, ARRAY_LEN(k_init_rt950_b));
    }
    return BK48XX_EINVAL;
}

int bk4829_idle(bk4829_t *dev) {
    return wr(dev, BK4829_REG_30, BK4829_REG30_OFF);
}

int bk4829_sleep(bk4829_t *dev) {
    TRY(wr(dev, BK4829_REG_30, BK4829_REG30_OFF));
    return wr(dev, BK4829_REG_37, BK4829_REG37_SLEEP);
}

int bk4829_wake(bk4829_t *dev, uint32_t settle_us) {
    TRY(wr(dev, BK4829_REG_37, BK4829_REG37_ON));
    bk48xx_delay_us(dev->hal, settle_us);
    return BK48XX_OK;
}

/* ----------------------------------------------------------------------------------------
 * Frequency
 * -------------------------------------------------------------------------------------- */

uint32_t bk4829_freq_to_word(uint32_t hz) {
    return hz / 10u;
}

bool bk4829_freq_valid(uint32_t hz) {
    return (hz >= BK4829_FREQ_LOW_MIN_HZ && hz <= BK4829_FREQ_LOW_MAX_HZ) ||
           (hz >= BK4829_FREQ_HIGH_MIN_HZ && hz <= BK4829_FREQ_HIGH_MAX_HZ);
}

int bk4829_set_frequency_unchecked(bk4829_t *dev, uint32_t hz) {
    uint32_t w = bk4829_freq_to_word(hz);
    TRY(wr(dev, BK4829_REG_38, U16(w & 0xFFFFu)));
    return wr(dev, BK4829_REG_39, U16(w >> 16));
}

int bk4829_set_frequency(bk4829_t *dev, uint32_t hz) {
    if (!bk4829_freq_valid(hz)) {
        return BK48XX_EINVAL;
    }
    return bk4829_set_frequency_unchecked(dev, hz);
}

uint16_t bk4829_xtal_trim_word(int16_t trim) {
    return U16((BK4829_REG_3B_RESET + (uint32_t)(uint16_t)trim) & 0xFFFFu);
}

int bk4829_set_xtal_trim(bk4829_t *dev, int16_t trim) {
    return wr(dev, BK4829_REG_3B, bk4829_xtal_trim_word(trim));
}

/* ----------------------------------------------------------------------------------------
 * Receive path
 * -------------------------------------------------------------------------------------- */

uint16_t bk4829_bw_word(uint8_t rf_code, uint8_t weak_code, uint8_t lpf2_code, uint8_t mode,
                        bool demod_gain_6db) {
    uint16_t w = 0x0008u; /* bit 3 is set in every stock word */
    w = U16(w | ((rf_code & 7u) << 12) | ((weak_code & 7u) << 9) | ((lpf2_code & 7u) << 6));
    w = U16(w | ((mode & 3u) << 4));
    if (demod_gain_6db) {
        w = U16(w | 0x0004u);
    }
    return w;
}

uint32_t bk4829_rf_filter_hz(uint8_t code, bool doubled) {
    uint32_t hz = 2000u + (uint32_t)(code & 7u) * 500u;
    return doubled ? hz * 2u : hz;
}

int bk4829_set_bandwidth_word(bk4829_t *dev, uint16_t word) {
    return wr(dev, BK4829_REG_43, word);
}

int bk4829_set_bandwidth(bk4829_t *dev, bk4829_bw_preset_t preset) {
    switch (preset) {
    case BK4829_BW_WIDE:
        return wr(dev, BK4829_REG_43, BK4829_REG43_WIDE);
    case BK4829_BW_NARROW_K1:
        return wr(dev, BK4829_REG_43, BK4829_REG43_NARROW_K1);
    case BK4829_BW_NARROW_RT950:
        return wr(dev, BK4829_REG_43, BK4829_REG43_NARROW_RT950);
    case BK4829_BW_6K25:
        return wr(dev, BK4829_REG_43, BK4829_REG43_6K25);
    default:
        return BK48XX_EINVAL;
    }
}

int bk4829_set_demodulator(bk4829_t *dev, bk4829_demod_t mode, bk4829_demod_profile_t profile) {
    bool am = (mode == BK4829_DEMOD_AM);
    TRY(rmw(dev, BK4829_REG_31, BK4829_REG_31_AM_DEMOD_EN_MASK,
            am ? BK4829_REG_31_AM_DEMOD_EN_MASK : 0u));
    TRY(wr(dev, BK4829_REG_42, am ? 0x6F5Cu : 0x6B5Au));
    TRY(wr(dev, BK4829_REG_2A, am ? 0x7434u : 0x7400u));
    /* C046: AM REG_2B = 0x0400 (K1, K10 Pro stock); 0x0500 is the RT-950 variant. */
    TRY(wr(dev, BK4829_REG_2B, !am ? 0x0000u : (profile == BK4829_PROFILE_K1 ? 0x0400u : 0x0500u)));
    if (profile == BK4829_PROFILE_K1) {
        TRY(wr(dev, BK4829_REG_2F, am ? 0x9990u : 0x9890u));
    }
    return BK48XX_OK;
}

int bk4829_set_af_route(bk4829_t *dev, uint8_t route) {
    if (route > 15u) {
        return BK48XX_EINVAL;
    }
    return wr(dev, BK4829_REG_47, U16(BK4829_REG47_BASE | ((unsigned)route << 8)));
}

int bk4829_set_af_route_keyed(bk4829_t *dev) {
    return bk4829_set_af_route(dev, BK4829_AF_ROUTE_NORMAL);
}

int bk4829_af_gain2_db_x2(uint8_t code) {
    return (int)(code & 0x3Fu) - 56;
}

int bk4829_set_rx_audio_level(bk4829_t *dev, uint8_t gain2, uint8_t dac_gain) {
    if (gain2 > 63u || dac_gain > 15u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_48, 0x03FFu, U16(((unsigned)gain2 << 4) | dac_gain));
}

int bk4829_set_af_filters(bk4829_t *dev, uint16_t mask, uint16_t disabled) {
    mask &= 0x0707u; /* the documented disable bits only */
    return rmw(dev, BK4829_REG_2B, mask, disabled);
}

int bk4829_rx_on(bk4829_t *dev, bk4829_rx_style_t style) {
    switch (style) {
    case BK4829_RX_K1:
        TRY(wr(dev, BK4829_REG_37, BK4829_REG37_RX));
        /* fall through */
    case BK4829_RX_K1_FAST:
        /* REG_30 0 then 0xBFF1: the bit 15 0->1 transition recalibrates the VCO. */
        TRY(wr(dev, BK4829_REG_30, BK4829_REG30_OFF));
        return wr(dev, BK4829_REG_30, BK4829_REG30_RX);
    case BK4829_RX_RT950:
        TRY(wr(dev, BK4829_REG_30, BK4829_REG30_DAC_ONLY));
        bk48xx_delay_us(dev->hal, 50u);
        return wr(dev, BK4829_REG_30, BK4829_REG30_RX);
    default:
        return BK48XX_EINVAL;
    }
}

int bk4829_rx_off(bk4829_t *dev) {
    return wr(dev, BK4829_REG_30, BK4829_REG30_OFF);
}

int bk4829_tune_rx(bk4829_t *dev, uint32_t hz, bk4829_rx_style_t style) {
    TRY(bk4829_set_frequency(dev, hz));
    return bk4829_rx_on(dev, style);
}

/* ----------------------------------------------------------------------------------------
 * Squelch and measurements
 * -------------------------------------------------------------------------------------- */

const bk4829_squelch_cfg_t bk4829_squelch_default = {0x48, 0x46, 0x2E, 0x2F, 0x08, 0x20};

uint16_t bk4829_sql_delay_word(uint8_t open_delay, uint8_t close_delay, uint8_t glitch_open) {
    return U16(((open_delay & 0xFu) << 12) | ((close_delay & 0xFu) << 8) | glitch_open);
}

int bk4829_program_squelch(bk4829_t *dev, const bk4829_squelch_cfg_t *cfg,
                           bk4829_sql_order_t order) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    uint16_t w78 = U16(((unsigned)cfg->rssi_open << 8) | cfg->rssi_close);
    uint16_t w4f = U16(((cfg->noise_close & 0x7Fu) << 8) | (cfg->noise_open & 0x7Fu));
    if (order == BK4829_SQL_ORDER_K1) {
        TRY(wr(dev, BK4829_REG_70, 0x0000u));
        TRY(wr(dev, BK4829_REG_4D, U16(0xA000u | cfg->glitch_close)));
        TRY(wr(dev, BK4829_REG_4E, U16(0x6F00u | cfg->glitch_open)));
        TRY(wr(dev, BK4829_REG_4F, w4f));
        TRY(wr(dev, BK4829_REG_78, w78));
        return wr(dev, BK4829_REG_47, BK4829_REG47_BASE); /* AF mute before RX on */
    }
    if (order == BK4829_SQL_ORDER_RT950) {
        TRY(wr(dev, BK4829_REG_78, w78));
        TRY(wr(dev, BK4829_REG_4F, w4f));
        TRY(rmw(dev, BK4829_REG_4D, 0x00FFu, cfg->glitch_close));
        return rmw(dev, BK4829_REG_4E, 0x00FFu, cfg->glitch_open);
    }
    return BK48XX_EINVAL;
}

int bk4829_set_squelch_open_delay(bk4829_t *dev, uint8_t delay) {
    if (delay > 15u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_4E, BK4829_REG_4E_SQL_OPEN_DELAY_MASK, U16((unsigned)delay << 12));
}

int bk4829_set_squelch_close_delay(bk4829_t *dev, uint8_t delay) {
    if (delay > 15u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_4E, BK4829_REG_4E_SQL_CLOSE_DELAY_MASK, U16((unsigned)delay << 8));
}

/* INFER: BK4829 has no REG_77 page text; mode codes by BK4819 analogy (C054 keeps low byte). */
int bk4829_set_squelch_mode(bk4829_t *dev, uint8_t mode) {
    return rmw(dev, BK4829_REG_77, 0xFF00u, U16((unsigned)mode << 8));
}

int bk4829_squelch_is_open(bk4829_t *dev, bool *open) {
    uint16_t v;
    if (open == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_0C, &v));
    *open = (v & BK4829_REG_0C_SQUELCH_MASK) != 0u;
    return BK48XX_OK;
}

void bk4829_sql_debounce_init(bk4829_sql_debounce_t *d) {
    d->open_ms = 30u;
    d->close_ms = 100u;
    d->min_samples = 2u;
    d->state = false;
    d->last = false;
    d->stable_ms = 0u;
    d->samples = 0u;
}

bool bk4829_sql_debounce_update(bk4829_sql_debounce_t *d, bool raw_open, uint32_t dt_ms) {
    if (raw_open != d->last) {
        d->last = raw_open;
        d->stable_ms = 0u;
        d->samples = 1u;
    } else {
        d->stable_ms += dt_ms;
        if (d->samples < 255u) {
            d->samples++;
        }
    }
    uint32_t need = raw_open ? d->open_ms : d->close_ms;
    if (raw_open != d->state && d->stable_ms >= need && d->samples >= d->min_samples) {
        d->state = raw_open;
    }
    return d->state;
}

int bk4829_rssi_to_dbm_x2(uint16_t raw) {
    return (int)(raw & 0x1FFu) - 320;
}
int bk4829_rssi_to_dbm(uint16_t raw) {
    return (int)((raw & 0x1FFu) >> 1) - 160;
}

int bk4829_read_rssi_raw(bk4829_t *dev, uint16_t *raw) {
    TRY(rd(dev, BK4829_REG_67, raw));
    *raw &= BK4829_REG_67_RSSI_MASK;
    return BK48XX_OK;
}

int bk4829_read_rssi_dbm(bk4829_t *dev, int16_t *dbm) {
    uint16_t raw;
    if (dbm == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4829_read_rssi_raw(dev, &raw));
    *dbm = (int16_t)bk4829_rssi_to_dbm(raw);
    return BK48XX_OK;
}

int bk4829_read_noise(bk4829_t *dev, uint8_t *noise) {
    uint16_t v;
    if (noise == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_65, &v));
    *noise = (uint8_t)(v & BK4829_REG_65_EX_NOISE_MASK);
    return BK48XX_OK;
}

int bk4829_read_glitch(bk4829_t *dev, uint8_t *glitch) {
    uint16_t v;
    if (glitch == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_63, &v));
    *glitch = (uint8_t)(v & BK4829_REG_63_GLITCH_COUNT_MASK);
    return BK48XX_OK;
}

int bk4829_read_adc_strength(bk4829_t *dev, uint8_t *val) {
    uint16_t v;
    if (val == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_62, &v));
    *val = (uint8_t)((v & BK4829_REG_62_RX_SIGNAL_STRENGTH_MASK) >> 8);
    return BK48XX_OK;
}

int bk4829_read_adjacent_power(bk4829_t *dev, uint8_t *upper, uint8_t *lower) {
    uint16_t v;
    if (upper == NULL || lower == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_66, &v));
    *upper = (uint8_t)((v & BK4829_REG_66_ADJ_POWER_UPPER_MASK) >> 8);
    *lower = (uint8_t)(v & BK4829_REG_66_ADJ_POWER_LOWER_MASK);
    return BK48XX_OK;
}

int bk4829_read_af_amplitude(bk4829_t *dev, uint8_t *val) {
    uint16_t v;
    if (val == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_6F, &v));
    *val = (uint8_t)(v & BK4829_REG_6F_AF_IN_AMPLITUDE_MASK);
    return BK48XX_OK;
}

int bk4829_read_af_freq_dhz(bk4829_t *dev, uint32_t *dhz) {
    uint16_t v;
    if (dhz == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_6E, &v));
    uint32_t nout = (v & BK4829_REG_6E_AF_FREQ_NOUT_MASK) >> BK4829_REG_6E_AF_FREQ_NOUT_SHIFT;
    uint32_t rout = v & BK4829_REG_6E_AF_FREQ_ROUT_MASK;
    /* 25390.625 Hz x 10 = 253906.25; nout * 25390625 / (rout * 100), rounded. */
    *dhz = rout == 0u ? 0u : (nout * 25390625u + 50u * rout) / (100u * rout);
    return BK48XX_OK;
}

/* First RSSI after a retune can be stale (SINGLE; K1 scanner/spectrum); glitch wait from
 * rssi-noise-glitch.md (>= 200 = busy, at most 8 reads). */
int bk4829_read_rssi_settled(bk4829_t *dev, uint32_t settle_us, uint16_t *raw) {
    uint16_t discard;
    uint8_t glitch;
    bk48xx_delay_us(dev->hal, settle_us);
    for (unsigned i = 0; i < 8u; i++) {
        TRY(bk4829_read_glitch(dev, &glitch));
        if (glitch < 200u) {
            break;
        }
        bk48xx_delay_us(dev->hal, 100u);
    }
    TRY(bk4829_read_rssi_raw(dev, &discard));
    return bk4829_read_rssi_raw(dev, raw);
}

/* ----------------------------------------------------------------------------------------
 * AGC, AFC
 * -------------------------------------------------------------------------------------- */

static const int8_t k_lna_short_db[4] = {-19, -16, -11, 0};
static const int8_t k_lna_db[8] = {-24, -19, -14, -9, -6, -4, -2, 0};
static const int8_t k_mixer_db[4] = {-8, -6, -3, 0};
static const int8_t k_pga_db[8] = {-33, -27, -21, -15, -9, -6, -3, 0};

uint16_t bk4829_agc_gain_word(uint8_t lna_short, uint8_t lna, uint8_t mixer, uint8_t pga) {
    return U16(((lna_short & 3u) << 8) | ((lna & 7u) << 5) | ((mixer & 3u) << 3) | (pga & 7u));
}

int bk4829_agc_word_db(uint16_t word) {
    return k_lna_short_db[(word >> 8) & 3u] + k_lna_db[(word >> 5) & 7u] +
           k_mixer_db[(word >> 3) & 3u] + k_pga_db[word & 7u];
}

uint16_t bk4829_agc_threshold_word(uint8_t high_db, uint8_t low_db, uint8_t lo_select) {
    return U16(((lo_select & 3u) << 14) | ((high_db & 0x7Fu) << 7) | (low_db & 0x7Fu));
}

uint16_t bk4829_agc_fix_field(int8_t index) {
    return index >= 0 ? (uint16_t)index : (uint16_t)(8 + index);
}

/* BK4829 stock tables (MULTI); the BK4819 K5 values must not be used (diff-vs-bk4819.md s.5). */
int bk4829_agc_load_stock(bk4829_t *dev) {
    static const reg_write_t t[] = {
        {BK4829_REG_10, 0x0318u}, {BK4829_REG_11, 0x033Au}, {BK4829_REG_12, 0x03DBu},
        {BK4829_REG_13, 0x03DFu}, {BK4829_REG_14, 0x0210u}, {BK4829_REG_49, 0x2AB2u},
        {BK4829_REG_7B, 0x73DCu},
    };
    return wr_table(dev, t, ARRAY_LEN(t));
}

int bk4829_agc_auto(bk4829_t *dev) {
    return rmw(dev, BK4829_REG_7E, BK4829_REG_7E_AGC_FIX_MODE_MASK, 0u);
}

int bk4829_agc_fix(bk4829_t *dev, int8_t index) {
    if (index < -4 || index > 3) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_7E, 0xF000u,
               U16(BK4829_REG_7E_AGC_FIX_MODE_MASK | (bk4829_agc_fix_field(index) << 12)));
}

int bk4829_set_manual_gain(bk4829_t *dev, uint16_t word) {
    TRY(wr(dev, BK4829_REG_13, U16(word & 0x03FFu)));
    return bk4829_agc_fix(dev, 3);
}

int bk4829_set_dc_filters(bk4829_t *dev, uint8_t tx, uint8_t rx) {
    if (tx > 7u || rx > 7u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_7E, 0x003Fu, U16(((unsigned)tx << 3) | rx));
}

int bk4829_afc_set(bk4829_t *dev, bool enable, uint8_t range) {
    if (range > 7u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_73,
               U16(BK4829_REG_73_AFC_RANGE_MASK | BK4829_REG_73_AFC_DISABLE_MASK),
               U16(((unsigned)range << 11) | (enable ? 0u : BK4829_REG_73_AFC_DISABLE_MASK)));
}

/* Scale 10/3 Hz per count is the documented default (conflicts.md C033). */
int32_t bk4829_afc_offset_hz(int16_t raw) {
    return ((int32_t)raw * 10) / 3;
}

int bk4829_afc_read_raw(bk4829_t *dev, int16_t *raw) {
    uint16_t v;
    if (raw == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_6D, &v));
    *raw = (int16_t)v;
    return BK48XX_OK;
}

/* ----------------------------------------------------------------------------------------
 * Compander, noise gate, HPF1, emphasis
 * -------------------------------------------------------------------------------------- */

int bk4829_set_compander(bk4829_t *dev, bool enable) {
    return rmw(dev, BK4829_REG_31, BK4829_REG_31_COMPANDER_EN_MASK,
               enable ? BK4829_REG_31_COMPANDER_EN_MASK : 0u);
}

/* NOVEL: gate level and time constants come from the vendor register table only; stock init
 * writes REG_28 = 0x0B40 / REG_2A = 0x6600 once. */
int bk4829_set_noise_gate(bk4829_t *dev, bool enable, uint8_t level, uint8_t release,
                          uint8_t attack) {
    if (release > 7u || attack > 7u) {
        return BK48XX_EINVAL;
    }
    TRY(rmw(dev, BK4829_REG_28, 0x01FFu, U16((enable ? 0x0100u : 0u) | level)));
    return rmw(dev, BK4829_REG_2A, BK4829_REG_2A_NOISE_GATE_TIME_CONST_MASK,
               U16(((unsigned)release << 11) | ((unsigned)attack << 8)));
}

int bk4829_set_hpf1(bk4829_t *dev, uint8_t rx_code, uint8_t tx_code) {
    if (rx_code > 7u || tx_code > 7u) {
        return BK48XX_EINVAL;
    }
    TRY(rmw(dev, BK4829_REG_28, BK4829_REG_28_RX_DC_FILTER_BW_MASK, U16((unsigned)rx_code << 9)));
    return rmw(dev, BK4829_REG_29, BK4829_REG_29_TX_DC_FILTER_BW_MASK, U16((unsigned)tx_code << 9));
}

/* NOVEL: register descriptions only (REG_2C<5:0>, REG_2F<13:8>; 24 = 0 dB, 1 dB per step). */
int bk4829_set_emphasis_gain(bk4829_t *dev, uint8_t pre_code, uint8_t de_code) {
    if (pre_code > 63u || de_code > 63u) {
        return BK48XX_EINVAL;
    }
    TRY(rmw(dev, BK4829_REG_2C, BK4829_REG_2C_PRE_EMPHASIS_GAIN_MASK, pre_code));
    return rmw(dev, BK4829_REG_2F, BK4829_REG_2F_DE_EMPHASIS_GAIN_MASK,
               U16((unsigned)de_code << 8));
}

/* NOVEL: register descriptions only (REG_2F<7:5> factor 000 bypass .. 111 hard limit). */
int bk4829_set_soft_limiter(bk4829_t *dev, uint8_t factor, uint8_t threshold) {
    if (factor > 7u || threshold > 31u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_2F, 0x00FFu, U16(((unsigned)factor << 5) | threshold));
}

/* ----------------------------------------------------------------------------------------
 * Transmit
 * -------------------------------------------------------------------------------------- */

uint16_t bk4829_mic_word(uint16_t base, uint8_t gain) {
    return U16((base & 0xFFC0u) | (gain & 0x3Fu));
}

int bk4829_set_mic_gain(bk4829_t *dev, uint8_t gain) {
    if (gain > 63u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_7D, BK4829_REG_7D_MIC_SENSITIVITY_MASK, gain);
}

int bk4829_set_alc(bk4829_t *dev, bool alc_enabled, bool mic_agc_enabled) {
    TRY(rmw(dev, BK4829_REG_7D, BK4829_REG_7D_ALC_DISABLE_MASK,
            alc_enabled ? 0u : BK4829_REG_7D_ALC_DISABLE_MASK));
    return rmw(dev, BK4829_REG_19, BK4829_REG_19_MIC_AGC_DISABLE_MASK,
               mic_agc_enabled ? 0u : BK4829_REG_19_MIC_AGC_DISABLE_MASK);
}

int bk4829_set_tx_deviation(bk4829_t *dev, uint16_t dev12) {
    if (dev12 > 0x0FFFu) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_40, BK4829_REG_40_TX_DEVIATION_MASK, dev12);
}

int bk4829_tx_audio_mute(bk4829_t *dev, bool mute) {
    return wr(dev, BK4829_REG_50, mute ? BK4829_REG50_MUTED : BK4829_REG50_UNMUTED);
}

uint16_t bk4829_pa_word(uint8_t bias, bool enable, uint8_t gain1, uint8_t gain2) {
    return U16(((unsigned)bias << 8) | (enable ? 0x80u : 0u) | ((gain1 & 7u) << 3) | (gain2 & 7u));
}

uint8_t bk4829_pa_gain_for_hz(uint32_t hz) {
    return hz < 280000000u ? 0x08u : 0x22u;
}

int bk4829_set_pa(bk4829_t *dev, uint8_t bias, uint32_t hz) {
    return wr(dev, BK4829_REG_36, U16(((unsigned)bias << 8) | 0x80u | bk4829_pa_gain_for_hz(hz)));
}

int bk4829_pa_off(bk4829_t *dev) {
    return wr(dev, BK4829_REG_36, BK4829_REG36_PA_OFF);
}

int bk4829_tx_on(bk4829_t *dev) {
    TRY(wr(dev, BK4829_REG_37, BK4829_REG37_ON));
    TRY(wr(dev, BK4829_REG_52, BK4829_REG52_RESET));
    TRY(wr(dev, BK4829_REG_30, BK4829_REG30_OFF));
    return wr(dev, BK4829_REG_30, BK4829_REG30_TX_VOICE);
}

int bk4829_tx_key_up(bk4829_t *dev, uint32_t hz, bool narrow, uint16_t reg7d) {
    uint16_t v;
    if (!bk4829_freq_valid(hz)) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_37, BK4829_REG37_ON));
    TRY(wr(dev, BK4829_REG_30, BK4829_REG30_OFF));
    bk48xx_delay_us(dev->hal, 50u);
    TRY(bk4829_set_af_route_keyed(dev));
    TRY(bk4829_set_frequency_unchecked(dev, hz));
    TRY(wr(dev, BK4829_REG_43, narrow ? BK4829_REG43_NARROW_RT950 : BK4829_REG43_WIDE));
    TRY(wr(dev, BK4829_REG_50, BK4829_REG50_UNMUTED));
    /* Sub-tone reset: REG_51 = 0, REG_52 masked (narrow 0x0FFF, wide 0x1FFF), REG_51 = 0. */
    TRY(wr(dev, BK4829_REG_51, 0x0000u));
    TRY(rd(dev, BK4829_REG_52, &v));
    TRY(wr(dev, BK4829_REG_52, U16(v & (narrow ? 0x0FFFu : 0x1FFFu))));
    TRY(wr(dev, BK4829_REG_51, 0x0000u));
    TRY(wr(dev, BK4829_REG_7D, reg7d));
    TRY(rmw(dev, BK4829_REG_31, BK4829_REG_31_SCRAMBLE_EN_MASK, 0u));
    TRY(bk4829_set_tx_deviation(dev, BK4829_DEV_VOICE));
    TRY(wr(dev, BK4829_REG_30, narrow ? BK4829_REG30_OFF : BK4829_REG30_DAC_ONLY));
    bk48xx_delay_us(dev->hal, 50u);
    return wr(dev, BK4829_REG_30, BK4829_REG30_TX_VOICE);
}

int bk4829_tx_off(bk4829_t *dev, bk4829_tx_off_style_t style) {
    if (style == BK4829_TX_OFF_RT950) {
        TRY(rmw(dev, BK4829_REG_36, BK4829_REG_36_PACTL_OUT_EN_MASK, 0u));
        return wr(dev, BK4829_REG_30, BK4829_REG30_OFF);
    }
    if (style == BK4829_TX_OFF_K10PRO) {
        TRY(wr(dev, BK4829_REG_36, 0x0000u));
        TRY(wr(dev, BK4829_REG_30, BK4829_REG30_OFF));
        TRY(wr(dev, BK4829_REG_50, BK4829_REG50_MUTED));
        return wr(dev, BK4829_REG_36, BK4829_REG36_PA_OFF);
    }
    return BK48XX_EINVAL;
}

/* ----------------------------------------------------------------------------------------
 * Sub-tones
 * -------------------------------------------------------------------------------------- */

uint16_t bk4829_ctc1_word(uint16_t dhz) {
    /* dhz / 10 * 20.64888 = dhz * 2.064888; 64-bit to avoid overflow above 208 Hz. */
    return sat16(((uint64_t)dhz * 2064888u + 500000u) / 1000000u);
}

uint16_t bk4829_ctc2_word(uint16_t dhz) {
    return dhz == 0u ? 0u : U16((253910u + dhz / 2u) / dhz);
}

uint32_t bk4829_dcs_word(uint16_t code_octal) {
    unsigned d0 = code_octal % 10u, d1 = (code_octal / 10u) % 10u, d2 = (code_octal / 100u) % 10u;
    if (code_octal > 777u || d0 > 7u || d1 > 7u || d2 > 7u) {
        return 0u;
    }
    uint32_t data = 0x800u | (d2 * 64u + d1 * 8u + d0);
    /* (23,12) Golay: remainder of data * x^11 modulo g(x) = 0xC75. */
    uint32_t r = data << 11;
    for (int bit = 22; bit >= 11; bit--) {
        if ((r >> bit) & 1u) {
            r ^= 0xC75u << (bit - 11);
        }
    }
    return data | ((r & 0x7FFu) << 12);
}

static const uint16_t k_dcs_codes[] = {
    23,  25,  26,  31,  32,  36,  43,  47,  51,  53,  54,  65,  71,  72,  73,  74,  114, 115,
    116, 122, 125, 131, 132, 134, 143, 145, 152, 155, 156, 162, 165, 172, 174, 205, 212, 223,
    225, 226, 243, 244, 245, 246, 251, 252, 255, 261, 263, 265, 266, 271, 274, 306, 311, 315,
    325, 331, 332, 343, 346, 351, 356, 364, 365, 371, 411, 412, 413, 423, 431, 432, 445, 446,
    452, 454, 455, 462, 464, 465, 466, 503, 506, 516, 523, 526, 532, 546, 565, 606, 612, 624,
    627, 631, 632, 654, 662, 664, 703, 712, 723, 731, 732, 734, 743, 754};

bool bk4829_dcs_code_is_standard(uint16_t code_octal) {
    for (size_t i = 0; i < ARRAY_LEN(k_dcs_codes); i++) {
        if (k_dcs_codes[i] == code_octal) {
            return true;
        }
    }
    return false;
}

static const uint16_t k_ctcss_dhz[] = {670,  693,  719,  744,  770,  797,  825,  854,  885,  915,
                                       948,  974,  1000, 1035, 1072, 1109, 1148, 1188, 1230, 1273,
                                       1318, 1365, 1413, 1462, 1514, 1567, 1598, 1622, 1655, 1679,
                                       1713, 1738, 1773, 1799, 1835, 1862, 1899, 1928, 1966, 1995,
                                       2035, 2065, 2107, 2181, 2257, 2291, 2336, 2418, 2503, 2541};

uint16_t bk4829_ctcss_nearest_dhz(uint16_t dhz) {
    uint16_t best = k_ctcss_dhz[0];
    unsigned best_d = 0xFFFFu;
    for (size_t i = 0; i < ARRAY_LEN(k_ctcss_dhz); i++) {
        unsigned d = dhz > k_ctcss_dhz[i] ? (unsigned)(dhz - k_ctcss_dhz[i])
                                          : (unsigned)(k_ctcss_dhz[i] - dhz);
        if (d < best_d) {
            best_d = d;
            best = k_ctcss_dhz[i];
        }
    }
    return best;
}

uint16_t bk4829_ctcss_scan_to_dhz(uint16_t count, uint32_t scale_x1000) {
    if (scale_x1000 == 0u) {
        return 0u;
    }
    return U16(((uint32_t)(count & 0x1FFFu) * 10000u + scale_x1000 / 2u) / scale_x1000);
}

int bk4829_ctcss_rx(bk4829_t *dev, uint16_t dhz, uint8_t gain) {
    uint16_t w = bk4829_ctc1_word(dhz);
    if (w == 0u || w > 0x1FFFu || gain > 0x7Fu) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_51, U16(BK4829_REG51_MODE_CTCSS | gain)));
    TRY(wr(dev, BK4829_REG_07, w));
    return wr(dev, BK4829_REG_52, BK4829_REG52_CTCSS_RX);
}

int bk4829_ctcss_tx(bk4829_t *dev, uint16_t dhz, uint8_t gain) {
    uint16_t w = bk4829_ctc1_word(dhz);
    if (w == 0u || w > 0x1FFFu || gain > 0x7Fu) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_51, U16(BK4829_REG51_TX_EN | BK4829_REG51_MODE_CTCSS | gain)));
    return wr(dev, BK4829_REG_07, w);
}

int bk4829_tail_detect(bk4829_t *dev) {
    /* Detect word 462 (K1 stock, vendor example) per conflicts.md C016. */
    return wr(dev, BK4829_REG_07, U16(0x2000u | bk4829_ctc2_word(550u)));
}

int bk4829_tail_tx(bk4829_t *dev, bk4829_tail_t kind, uint8_t gain) {
    uint16_t v;
    if (gain > 0x7Fu) {
        return BK48XX_EINVAL;
    }
    switch (kind) {
    case BK4829_TAIL_DCS_134HZ:
        TRY(wr(dev, BK4829_REG_52, BK4829_REG52_TAIL_DCS));
        return wr(dev, BK4829_REG_51, U16(BK4829_REG51_TX_EN | gain));
    case BK4829_TAIL_SHIFT_120:
    case BK4829_TAIL_SHIFT_180:
    case BK4829_TAIL_SHIFT_240: {
        unsigned phase = (unsigned)kind; /* 1, 2, 3 = 120, 180, 240 degrees */
        TRY(rd(dev, BK4829_REG_52, &v));
        return wr(dev, BK4829_REG_52, U16((v & 0x1FFFu) | 0x8000u | (phase << 13)));
    }
    case BK4829_TAIL_TONE_55HZ:
        /* TX word 0x0471 on BK4829 (stock capture); 0x046F on BK4819 (C016). */
        TRY(wr(dev, BK4829_REG_51, U16(BK4829_REG51_TX_EN | BK4829_REG51_MODE_CTCSS | gain)));
        TRY(wr(dev, BK4829_REG_07, 0x0471u));
        TRY(rd(dev, BK4829_REG_52, &v));
        return wr(dev, BK4829_REG_52, U16(v & 0x1FFFu));
    default:
        return BK48XX_EINVAL;
    }
}

/* C048: on the BK4829, REG_51<13> = 1 sends the codeword as given, 0 sends its complement.
 * The normal codeword is always loaded; an inverted code clears bit 13. */
int bk4829_dcs_set(bk4829_t *dev, uint16_t code_octal, bool inverted, uint8_t gain) {
    uint32_t w = bk4829_dcs_word(code_octal);
    if (w == 0u || gain > 0x7Fu) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_51,
           U16(BK4829_REG51_TX_EN | (inverted ? 0u : BK4829_REG51_POLARITY) | gain)));
    TRY(wr(dev, BK4829_REG_07, 0x0AD7u));
    TRY(wr(dev, BK4829_REG_08, U16(w & 0xFFFu)));
    return wr(dev, BK4829_REG_08, U16(0x8000u | ((w >> 12) & 0xFFFu)));
}

int bk4829_subtone_off(bk4829_t *dev) {
    return wr(dev, BK4829_REG_51, 0x0000u);
}

int bk4829_read_status(bk4829_t *dev, uint16_t *status) {
    return rd(dev, BK4829_REG_0C, status);
}

int bk4829_subtone_scan_start(bk4829_t *dev, uint8_t gain) {
    if (gain > 0x7Fu) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_51, gain));
    return wr(dev, BK4829_REG_07, 0x0AD7u);
}

int bk4829_subtone_scan_read(bk4829_t *dev, uint32_t scale_x1000, bk4829_subtone_result_t *out) {
    uint16_t v68, v69, v6a;
    if (out == NULL) {
        return BK48XX_EINVAL;
    }
    out->kind = BK4829_SCAN_NONE;
    out->ctcss_dhz = 0u;
    out->dcs_word = 0u;
    TRY(rd(dev, BK4829_REG_68, &v68));
    TRY(rd(dev, BK4829_REG_69, &v69));
    if ((v69 & BK4829_REG_69_CDCSS_SCAN_BUSY_MASK) == 0u) {
        TRY(rd(dev, BK4829_REG_6A, &v6a));
        out->kind = BK4829_SCAN_DCS;
        out->dcs_word = ((uint32_t)(v69 & 0x0FFFu) << 12) | (v6a & 0x0FFFu);
    } else if ((v68 & BK4829_REG_68_CTCSS_SCAN_BUSY_MASK) == 0u) {
        out->kind = BK4829_SCAN_CTCSS;
        out->ctcss_dhz = bk4829_ctcss_scan_to_dhz(v68, scale_x1000);
    }
    return BK48XX_OK;
}

/* ----------------------------------------------------------------------------------------
 * Tones, DTMF, beep, scrambler
 * -------------------------------------------------------------------------------------- */

uint16_t bk4829_tone_word(uint32_t hz) {
    return sat16(((uint64_t)hz * 1032444u + 50000u) / 100000u);
}

uint16_t bk4829_tone_word_dhz(uint32_t dhz) {
    return sat16(((uint64_t)dhz * 1032444u + 500000u) / 1000000u);
}

uint16_t bk4829_tone_gain_word(bool en1, uint8_t gain1, bool en2, uint8_t gain2) {
    return U16((en1 ? 0x8000u : 0u) | ((gain1 & 0x7Fu) << 8) | (en2 ? 0x80u : 0u) |
               (gain2 & 0x7Fu));
}

static const char k_dtmf_chars[] = "0123456789ABCD*#";
static const uint16_t k_dtmf_rows[4] = {697, 770, 852, 941};
static const uint16_t k_dtmf_cols[4] = {1209, 1336, 1477, 1633};

int bk4829_dtmf_code(char symbol) {
    for (int i = 0; i < 16; i++) {
        if (k_dtmf_chars[i] == symbol) {
            return i;
        }
    }
    return -1;
}

char bk4829_dtmf_char(uint8_t code) {
    return code < 16u ? k_dtmf_chars[code] : '?';
}

bool bk4829_dtmf_freqs(uint8_t code, uint16_t *row_hz, uint16_t *col_hz) {
    unsigned row, col;
    if (code > 15u || row_hz == NULL || col_hz == NULL) {
        return false;
    }
    if (code >= 1u && code <= 9u) { /* digits 1..9 */
        row = (code - 1u) / 3u;
        col = (code - 1u) % 3u;
    } else if (code == 0u) { /* '0' */
        row = 3u;
        col = 1u;
    } else if (code <= 13u) { /* A..D, codes 10..13 */
        row = code - 10u;
        col = 3u;
    } else { /* '*' = 14, '#' = 15 */
        row = 3u;
        col = code == 14u ? 0u : 2u;
    }
    *row_hz = k_dtmf_rows[row];
    *col_hz = k_dtmf_cols[col];
    return true;
}

int bk4829_tones_set(bk4829_t *dev, uint16_t f1_hz, uint8_t g1, uint16_t f2_hz, uint8_t g2) {
    if (g1 > 127u || g2 > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_71, bk4829_tone_word(f1_hz)));
    TRY(wr(dev, BK4829_REG_72, bk4829_tone_word(f2_hz)));
    return wr(dev, BK4829_REG_70, bk4829_tone_gain_word(true, g1, true, g2));
}

int bk4829_tone_tx(bk4829_t *dev, uint16_t hz, uint8_t gain) {
    if (gain > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_71, bk4829_tone_word(hz)));
    TRY(wr(dev, BK4829_REG_72, 0x0000u));
    return wr(dev, BK4829_REG_70, bk4829_tone_gain_word(true, gain, false, 0u));
}

int bk4829_tones_off(bk4829_t *dev) {
    return wr(dev, BK4829_REG_70, 0x0000u);
}

int bk4829_dtmf_tx_symbol(bk4829_t *dev, uint8_t code) {
    uint16_t row, col;
    if (!bk4829_dtmf_freqs(code, &row, &col)) {
        return BK48XX_EINVAL;
    }
    return bk4829_tones_set(dev, row, 0x45u, col, 0x45u);
}

int bk4829_tx_switch_to_tones(bk4829_t *dev, bool wide, uint16_t f1_hz, uint16_t f2_hz,
                              uint8_t gain) {
    if (gain > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_30, wide ? BK4829_REG30_DAC_ONLY : BK4829_REG30_OFF));
    bk48xx_delay_us(dev->hal, 50u);
    TRY(wr(dev, BK4829_REG_71, bk4829_tone_word(f1_hz)));
    TRY(wr(dev, BK4829_REG_72, bk4829_tone_word(f2_hz)));
    TRY(wr(dev, BK4829_REG_70, bk4829_tone_gain_word(true, gain, f2_hz != 0u, gain)));
    TRY(bk4829_set_tx_deviation(dev, BK4829_DEV_TONE));
    TRY(wr(dev, BK4829_REG_47, BK4829_REG47_BASE));
    return wr(dev, BK4829_REG_30, BK4829_REG30_TX_TONE);
}

int bk4829_tx_switch_to_voice(bk4829_t *dev, bool wide) {
    TRY(wr(dev, BK4829_REG_30, wide ? BK4829_REG30_DAC_ONLY : BK4829_REG30_OFF));
    TRY(wr(dev, BK4829_REG_70, 0x0000u));
    TRY(bk4829_set_tx_deviation(dev, BK4829_DEV_VOICE));
    TRY(bk4829_set_af_route_keyed(dev));
    return wr(dev, BK4829_REG_30, BK4829_REG30_TX_VOICE);
}

int bk4829_beep_on(bk4829_t *dev, uint16_t hz) {
    TRY(wr(dev, BK4829_REG_70, 0xE000u)); /* tone 1 enabled, gain 0x60 */
    TRY(wr(dev, BK4829_REG_71, bk4829_tone_word(hz)));
    TRY(bk4829_set_af_route(dev, BK4829_AF_ROUTE_BEEP_TX));
    TRY(wr(dev, BK4829_REG_30, BK4829_REG30_OFF));
    return wr(dev, BK4829_REG_30, BK4829_REG30_BEEP);
}

int bk4829_beep_off(bk4829_t *dev) {
    TRY(wr(dev, BK4829_REG_70, 0x0000u));
    return bk4829_set_af_route(dev, BK4829_AF_ROUTE_MUTE);
}

uint16_t bk4829_reg24_word(uint8_t threshold, bool dtmf_mode, uint8_t symbols) {
    return U16(0x8000u | ((unsigned)threshold << 7) | 0x0040u | 0x0020u |
               (dtmf_mode ? 0x0010u : 0u) | (symbols & 0xFu));
}

int bk4829_dtmf_rx_enable(bk4829_t *dev, uint16_t reg24) {
    TRY(wr(dev, BK4829_REG_21, 0x06D8u));
    TRY(wr(dev, BK4829_REG_24, reg24));
    TRY(wr(dev, BK4829_REG_70, 0xC5C5u)); /* shared with tone TX and FSK: caller owns REG_70 */
    return bk4829_irq_update_mask(dev, BK4829_IRQ_DTMF, 0u);
}

int bk4829_dtmf_rx_disable(bk4829_t *dev) {
    TRY(wr(dev, BK4829_REG_70, 0x0000u));
    TRY(rmw(dev, BK4829_REG_24, BK4829_REG_24_DTMF_SELCALL_EN_MASK, 0u));
    return bk4829_irq_update_mask(dev, 0u, BK4829_IRQ_DTMF);
}

int bk4829_dtmf_read_code(bk4829_t *dev, uint8_t *code) {
    uint16_t v;
    if (code == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_0B, &v));
    *code = (uint8_t)((v & BK4829_REG_0B_DTMF_5TONE_CODE_RECEIVED_MASK) >> 8);
    return BK48XX_OK;
}

/* NOVEL: SelCall mode is REG_24<4> = 0 with a symbol count in <3:0>; REG_21 = 0x06FD is the
 * single K10 Pro stock value. No procedure in any source for the BK4829. */
int bk4829_selcall_rx_enable(bk4829_t *dev, uint8_t threshold, uint8_t max_symbols) {
    TRY(wr(dev, BK4829_REG_21, 0x06FDu));
    return wr(dev, BK4829_REG_24, bk4829_reg24_word(threshold, false, max_symbols));
}

uint16_t bk4829_scrambler_word(uint16_t hz) {
    return (hz < 2600u || hz > 3500u) ? 0u : bk4829_tone_word(hz);
}

int bk4829_set_scrambler(bk4829_t *dev, bool enable, uint16_t hz) {
    if (!enable) {
        return rmw(dev, BK4829_REG_31, BK4829_REG_31_SCRAMBLE_EN_MASK, 0u);
    }
    uint16_t w = bk4829_scrambler_word(hz);
    if (w == 0u) {
        return BK48XX_EINVAL;
    }
    TRY(rmw(dev, BK4829_REG_31, BK4829_REG_31_SCRAMBLE_EN_MASK, BK4829_REG_31_SCRAMBLE_EN_MASK));
    return wr(dev, BK4829_REG_71, w);
}

/* ----------------------------------------------------------------------------------------
 * FSK modem
 * -------------------------------------------------------------------------------------- */

uint16_t bk4829_fsk_baud_word(uint16_t baud) {
    return sat16(((uint64_t)baud * 1032444u + 50000u) / 100000u);
}

uint16_t bk4829_fsk_length_word(uint16_t bytes) {
    if (bytes < 1u || bytes > 2048u) {
        return 0xFFFFu; /* never a valid word: the largest valid one is 0xFFE0 */
    }
    unsigned n = (unsigned)bytes - 1u;
    return U16(((n & 0xFFu) << 8) | (((n >> 8) & 7u) << 5));
}

uint16_t bk4829_fsk_mode_word(const bk4829_fsk_cfg_t *cfg, bool enable) {
    /* Bits 7:6 = 11 are in every working BK4829 value although the table omits them. */
    return U16(((cfg->tx_mode & 7u) << 13) | ((cfg->rx_mode & 7u) << 10) |
               ((cfg->rx_gain & 3u) << 8) | 0x00C0u | ((cfg->preamble_type & 3u) << 4) |
               ((cfg->rx_bw & 7u) << 1) | (enable ? 1u : 0u));
}

uint16_t bk4829_fsk_ctrl_word(const bk4829_fsk_cfg_t *cfg) {
    unsigned plen =
        cfg->preamble_len < 1u ? 1u : (cfg->preamble_len > 16u ? 16u : cfg->preamble_len);
    return U16((cfg->scramble ? 0x2000u : 0u) | (cfg->invert_rx ? 0x0400u : 0u) |
               (cfg->invert_tx ? 0x0200u : 0u) | ((plen - 1u) << 4) | (cfg->sync4 ? 0x0008u : 0u));
}

void bk4829_fsk_word_to_bytes(uint16_t word, uint8_t out[2]) {
    out[0] = (uint8_t)(word & 0xFFu); /* BK4829: first byte off the air is the LOW half */
    out[1] = (uint8_t)(word >> 8);
}

int bk4829_fsk_off(bk4829_t *dev) {
    TRY(wr(dev, BK4829_REG_3F, 0x0000u));
    TRY(wr(dev, BK4829_REG_59, 0x0000u));
    TRY(wr(dev, BK4829_REG_58, 0x0000u));
    return wr(dev, BK4829_REG_02, 0x0000u);
}

int bk4829_fsk_configure(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    uint16_t len = bk4829_fsk_length_word(cfg->length);
    if (len == 0xFFFFu || cfg->tone2_gain > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_58, bk4829_fsk_mode_word(cfg, true)));
    TRY(wr(dev, BK4829_REG_70, U16(0x0080u | cfg->tone2_gain)));
    TRY(wr(dev, BK4829_REG_72, bk4829_fsk_baud_word(cfg->baud)));
    TRY(wr(dev, BK4829_REG_5A, U16(((unsigned)cfg->sync[0] << 8) | cfg->sync[1])));
    TRY(wr(dev, BK4829_REG_5B, U16(((unsigned)cfg->sync[2] << 8) | cfg->sync[3])));
    /* REG_5C<6> = CRC enable; 0x5665 / 0x5625 are the stock words with and without CRC. */
    TRY(wr(dev, BK4829_REG_5C, cfg->crc ? 0x5665u : 0x5625u));
    TRY(wr(dev, BK4829_REG_5D, len));
    if (cfg->fifo_thr >= 0) {
        TRY(wr(dev, BK4829_REG_5E, U16(cfg->fifo_thr)));
    }
    return BK48XX_OK;
}

int bk4829_fsk_rx_arm(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    uint16_t base = bk4829_fsk_ctrl_word(cfg);
    TRY(bk4829_fsk_off(dev));
    TRY(bk4829_fsk_configure(dev, cfg));
    TRY(wr(dev, BK4829_REG_59, base));
    TRY(wr(dev, BK4829_REG_59, U16(base | BK4829_REG_59_CLR_RX_FIFO_MASK)));
    TRY(wr(dev, BK4829_REG_59, U16(base | BK4829_REG_59_FSK_RX_EN_MASK)));
    TRY(wr(dev, BK4829_REG_02, 0x0000u));
    /* RX sync, FIFO almost full, RX finished. */
    return bk4829_irq_update_mask(
        dev, U16(BK4829_IRQ_FSK_SYNC | BK4829_IRQ_FSK_RX_AF | BK4829_IRQ_FSK_RX_DONE), 0u);
}

int bk4829_fsk_rx_clear(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    uint16_t base = bk4829_fsk_ctrl_word(cfg);
    TRY(wr(dev, BK4829_REG_59,
           U16(base | BK4829_REG_59_CLR_RX_FIFO_MASK | BK4829_REG_59_FSK_RX_EN_MASK)));
    return wr(dev, BK4829_REG_59, U16(base | BK4829_REG_59_FSK_RX_EN_MASK));
}

int bk4829_fsk_read_word(bk4829_t *dev, uint16_t *word) {
    return rd(dev, BK4829_REG_5F, word);
}

int bk4829_fsk_read_bytes(bk4829_t *dev, uint8_t out[2]) {
    uint16_t w;
    if (out == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4829_fsk_read_word(dev, &w));
    bk4829_fsk_word_to_bytes(w, out);
    return BK48XX_OK;
}

int bk4829_fsk_status(bk4829_t *dev, uint16_t *reg0b) {
    return rd(dev, BK4829_REG_0B, reg0b);
}

int bk4829_fsk_tx_configure(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg) {
    if (cfg == NULL || cfg->baud > 1200u || cfg->tx_mode == 3u) {
        return BK48XX_EINVAL; /* 2400 baud TX unresolved (conflicts.md C040) */
    }
    return bk4829_fsk_configure(dev, cfg);
}

int bk4829_fsk_tx_end(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(wr(dev, BK4829_REG_02, 0x0000u));
    TRY(rmw(dev, BK4829_REG_3F, 0xF002u, 0x0000u));
    /* Scrambler bit only on the TX-enable write (stock K1 sequence). */
    return wr(dev, BK4829_REG_59,
              U16(bk4829_fsk_ctrl_word(cfg) & ~BK4829_REG_59_FSK_SCRAMBLE_EN_MASK));
}

int bk4829_fsk_send(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg, const uint16_t *words, size_t n,
                    uint32_t timeout_ms) {
    if (cfg == NULL || words == NULL || n == 0u || n > 128u) {
        return BK48XX_EINVAL;
    }
    uint16_t ctrl = bk4829_fsk_ctrl_word(cfg);
    uint16_t base = U16(ctrl & ~BK4829_REG_59_FSK_SCRAMBLE_EN_MASK);
    int rc = BK48XX_ETIMEOUT;
    /* TX done interrupt only (other FSK bits off), as Ferrite; AirCopy writes 0x8000. */
    TRY(rmw(dev, BK4829_REG_3F, 0xF002u, BK4829_IRQ_FSK_TX_DONE));
    TRY(wr(dev, BK4829_REG_59, U16(base | BK4829_REG_59_CLR_TX_FIFO_MASK)));
    TRY(wr(dev, BK4829_REG_59, base));
    for (size_t i = 0; i < n; i++) {
        TRY(wr(dev, BK4829_REG_5F, words[i]));
    }
    bk48xx_delay_ms(dev->hal, 20u);
    TRY(wr(dev, BK4829_REG_59, U16(ctrl | BK4829_REG_59_FSK_TX_EN_MASK)));
    for (uint32_t t = 0; t < timeout_ms; t += 5u) {
        uint16_t v;
        bk48xx_delay_ms(dev->hal, 5u);
        TRY(rd(dev, BK4829_REG_0C, &v));
        if ((v & BK4829_REG_0C_IRQ_MASK) != 0u) {
            rc = BK48XX_OK;
            break;
        }
    }
    TRY(bk4829_fsk_tx_end(dev, cfg));
    return rc;
}

void bk4829_fsk_cfg_pocsag(bk4829_fsk_cfg_t *cfg, uint16_t baud) {
    cfg->tx_mode = 0u;
    cfg->rx_mode = 0u;
    cfg->rx_gain = 0u;
    cfg->preamble_type = 0u;
    cfg->rx_bw = baud >= 2400u ? 4u : 0u;
    cfg->baud = baud;
    cfg->tone2_gain = 0x43u;
    cfg->sync[0] = 0x7Cu;
    cfg->sync[1] = 0xD2u;
    cfg->sync[2] = 0x15u;
    cfg->sync[3] = 0xD8u;
    cfg->sync4 = true;
    cfg->preamble_len = 16u;
    cfg->crc = false;
    cfg->scramble = false;
    cfg->invert_rx = false;
    cfg->invert_tx = false;
    cfg->length = 2040u;
    cfg->fifo_thr = 0x3204;
}

void bk4829_fsk_cfg_aircopy(bk4829_fsk_cfg_t *cfg, uint16_t length) {
    cfg->tx_mode = 0u;
    cfg->rx_mode = 0u;
    cfg->rx_gain = 0u;
    cfg->preamble_type = 0u;
    cfg->rx_bw = 0u;
    cfg->baud = 1200u;
    cfg->tone2_gain = 0x43u;
    cfg->sync[0] = 0x85u; /* reset values of REG_5A / REG_5B */
    cfg->sync[1] = 0xCFu;
    cfg->sync[2] = 0xABu;
    cfg->sync[3] = 0x45u;
    cfg->sync4 = true;
    cfg->preamble_len = 7u;
    cfg->crc = true;
    cfg->scramble = false; /* 0x0868: scrambler off for non-BK partners */
    cfg->invert_rx = false;
    cfg->invert_tx = false;
    cfg->length = length;
    cfg->fifo_thr = 0x3204;
}

/* ----------------------------------------------------------------------------------------
 * Interrupts, GPIO, VOX, scans
 * -------------------------------------------------------------------------------------- */

int bk4829_irq_set_mask(bk4829_t *dev, uint16_t mask) {
    return wr(dev, BK4829_REG_3F, mask);
}

int bk4829_irq_update_mask(bk4829_t *dev, uint16_t set, uint16_t clear) {
    uint16_t v;
    TRY(rd(dev, BK4829_REG_3F, &v));
    return wr(dev, BK4829_REG_3F, U16((v & U16(~clear)) | set));
}

int bk4829_irq_clear(bk4829_t *dev) {
    return wr(dev, BK4829_REG_02, 0x0000u);
}

int bk4829_irq_poll(bk4829_t *dev, uint16_t *flags) {
    uint16_t st;
    if (flags == NULL) {
        return BK48XX_EINVAL;
    }
    *flags = 0u;
    TRY(rd(dev, BK4829_REG_0C, &st));
    if ((st & BK4829_REG_0C_IRQ_MASK) == 0u) {
        return BK48XX_OK;
    }
    /* The vendor requires the line to be cleared before REG_02 is read. */
    TRY(wr(dev, BK4829_REG_02, 0x0000u));
    return rd(dev, BK4829_REG_02, flags);
}

int bk4829_gpio_write(bk4829_t *dev, uint8_t pin, bool level) {
    if (pin > 6u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_33, U16((0x0100u | 0x0001u) << pin), U16((level ? 1u : 0u) << pin));
}

int bk4829_gpio_release(bk4829_t *dev, uint8_t pin) {
    if (pin > 6u) {
        return BK48XX_EINVAL;
    }
    return rmw(dev, BK4829_REG_33, U16(0x0100u << pin), U16(0x0100u << pin));
}

int bk4829_gpio_read(bk4829_t *dev, uint8_t pin, bool *level) {
    uint16_t v;
    if (pin > 6u || level == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4829_gpio_release(dev, pin));
    TRY(rd(dev, BK4829_REG_0A, &v));
    *level = ((v >> pin) & 1u) != 0u;
    return BK48XX_OK;
}

int bk4829_gpio_set_function(bk4829_t *dev, uint8_t pin, uint8_t type) {
    if (pin > 6u || type > 9u) {
        return BK48XX_EINVAL;
    }
    unsigned shift = (pin <= 3u ? pin : pin - 4u) * 4u;
    return rmw(dev, pin <= 3u ? BK4829_REG_34 : BK4829_REG_35, U16(0xFu << shift),
               U16((unsigned)type << shift));
}

int bk4829_gpio_write_raw(bk4829_t *dev, uint16_t reg33) {
    return wr(dev, BK4829_REG_33, reg33);
}

int bk4829_vox_config(bk4829_t *dev, uint16_t on_thr, uint16_t off_thr, uint8_t interval,
                      uint8_t delay) {
    if (on_thr > 0x7FFu || off_thr > 0x7FFu || interval > 31u || delay > 15u) {
        return BK48XX_EINVAL;
    }
    TRY(rmw(dev, BK4829_REG_46, BK4829_REG_46_VOX_OPEN_THR_MASK, on_thr));
    TRY(wr(dev, BK4829_REG_79, U16(((unsigned)interval << 11) | off_thr)));
    return rmw(dev, BK4829_REG_7A, BK4829_REG_7A_VOX_CLOSE_DELAY_MASK, U16((unsigned)delay << 12));
}

int bk4829_vox_enable(bk4829_t *dev, bool enable) {
    return rmw(dev, BK4829_REG_31, BK4829_REG_31_VOX_EN_MASK,
               enable ? BK4829_REG_31_VOX_EN_MASK : 0u);
}

int bk4829_vox_amplitude(bk4829_t *dev, uint16_t *amp) {
    return rd(dev, BK4829_REG_64, amp);
}

int bk4829_vox_active(bk4829_t *dev, bool *active) {
    uint16_t v;
    if (active == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_0C, &v));
    *active = (v & BK4829_REG_0C_VOX_MASK) != 0u;
    return BK48XX_OK;
}

int bk4829_freq_scan_start(bk4829_t *dev, uint8_t time) {
    if (time > 3u) {
        return BK48XX_EINVAL;
    }
    return wr(dev, BK4829_REG_32, U16(((unsigned)time << 14) | 0x0245u));
}

int bk4829_freq_scan_stop(bk4829_t *dev, uint8_t time) {
    if (time > 3u) {
        return BK48XX_EINVAL;
    }
    return wr(dev, BK4829_REG_32, U16(((unsigned)time << 14) | 0x0244u));
}

int bk4829_freq_scan_read(bk4829_t *dev, uint32_t *hz) {
    uint16_t hi, lo;
    if (hz == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(rd(dev, BK4829_REG_0D, &hi));
    if ((hi & BK4829_REG_0D_FREQ_SCAN_BUSY_MASK) != 0u) {
        return 1;
    }
    TRY(rd(dev, BK4829_REG_0E, &lo));
    *hz = ((((uint32_t)hi & BK4829_REG_0D_FREQ_SCAN_HI_MASK) << 16) | lo) * 10u;
    return 0;
}

int bk4829_sweep_point(bk4829_t *dev, uint32_t hz, uint32_t settle_us, uint16_t *raw) {
    if (raw == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4829_tune_rx(dev, hz, BK4829_RX_RT950));
    return bk4829_read_rssi_settled(dev, settle_us, raw);
}
