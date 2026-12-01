/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

#include "bk4819.h"

#include "bk48xx_bus.h"

/* Propagate the first failing status. */
#define TRY(expr)                                                                                  \
    do {                                                                                           \
        int rc_ = (expr);                                                                          \
        if (rc_ != BK48XX_OK) {                                                                    \
            return rc_;                                                                            \
        }                                                                                          \
    } while (0)

#define U16(x) ((uint16_t)(x))
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

/* ------------------------------------------------------------------------------------------ */
/* Raw access and small helpers                                                                */
/* ------------------------------------------------------------------------------------------ */

int bk4819_ctx_init(bk4819_t *ctx, const bk48xx_hal_t *hal) {
    if (ctx == NULL || hal == NULL) {
        return BK48XX_EINVAL;
    }
    ctx->hal = hal;
    ctx->xtal_family = BK4819_XTAL_FAMILY_26;
    return BK48XX_OK;
}

int bk4819_read_reg(bk4819_t *ctx, uint8_t reg, uint16_t *val) {
    return bk48xx_bus_read(ctx->hal, reg, val);
}

int bk4819_write_reg(bk4819_t *ctx, uint8_t reg, uint16_t val) {
    return bk48xx_bus_write(ctx->hal, reg, val);
}

int bk4819_modify_reg(bk4819_t *ctx, uint8_t reg, uint16_t mask, uint16_t val) {
    uint16_t v;
    TRY(bk4819_read_reg(ctx, reg, &v));
    v = U16((v & ~mask) | (val & mask));
    return bk4819_write_reg(ctx, reg, v);
}

static int wr(bk4819_t *ctx, uint8_t reg, uint16_t val) {
    return bk4819_write_reg(ctx, reg, val);
}

static void delay_ms(bk4819_t *ctx, uint32_t ms) {
    bk48xx_delay_ms(ctx->hal, ms);
}

/* Set or clear bits through read-modify-write. */
static int set_bits(bk4819_t *ctx, uint8_t reg, uint16_t mask, bool on) {
    return bk4819_modify_reg(ctx, reg, mask, on ? mask : 0u);
}

/* ------------------------------------------------------------------------------------------ */
/* Reset, init, power                                                                          */
/* ------------------------------------------------------------------------------------------ */

int bk4819_reset(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_00, 0x8000u));
    return wr(ctx, BK4819_REG_00, 0x0000u);
}

int bk4819_probe_id(bk4819_t *ctx, bool *ok) {
    uint16_t v;
    if (ok == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_00, &v));
    *ok = (v == BK4819_CHIP_ID);
    return BK48XX_OK;
}

bk4819_init_cfg_t bk4819_init_cfg_default(void) {
    bk4819_init_cfg_t c;
    c.pll_trim = 0x5454u;
    c.band_threshold = 0xA037u;
    c.gpio_state = 0x9000u;
    c.mic_sens_word = 0xE940u;
    c.af_gain_word = 0xB3A8u;
    c.mic_agc = true;
    return c;
}

int bk4819_dtmf_load_coefficients(bk4819_t *ctx) {
    /* coefficient n = cos(3 pi f K / 1024 / 128) * 128 style bytes, KB: features/dtmf.md */
    static const uint8_t coeff[16] = {0x6F, 0x6B, 0x67, 0x62, 0x50, 0x47, 0x3A, 0x2C,
                                      0x41, 0x37, 0x25, 0x17, 0xE4, 0xCB, 0xB5, 0x9F};
    unsigned n;
    for (n = 0; n < 16u; n++) {
        TRY(wr(ctx, BK4819_REG_09, U16((n << 12) | coeff[n])));
    }
    return BK48XX_OK;
}

int bk4819_agc_load_defaults(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_13, 0x03BEu));
    TRY(wr(ctx, BK4819_REG_12, 0x037Bu));
    TRY(wr(ctx, BK4819_REG_11, 0x027Bu));
    TRY(wr(ctx, BK4819_REG_10, 0x007Au));
    TRY(wr(ctx, BK4819_REG_14, 0x0019u));
    TRY(wr(ctx, BK4819_REG_49, 0x2A38u));
    return wr(ctx, BK4819_REG_7B, 0x8420u);
}

int bk4819_agc_load_am(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_13, 0x03BEu));
    TRY(wr(ctx, BK4819_REG_12, 0x037Bu));
    TRY(wr(ctx, BK4819_REG_11, 0x027Bu));
    TRY(wr(ctx, BK4819_REG_10, 0x007Au));
    TRY(wr(ctx, BK4819_REG_14, 0x0000u));
    TRY(wr(ctx, BK4819_REG_49, 0x1920u)); /* (50 << 7) | 32 */
    return wr(ctx, BK4819_REG_7B, 0x8420u);
}

int bk4819_init_ex(bk4819_t *ctx, const bk4819_init_cfg_t *cfg) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_reset(ctx));
    TRY(wr(ctx, BK4819_REG_37, BK4819_POWER_TX));
    TRY(wr(ctx, BK4819_REG_36, 0x0022u)); /* PA bias 0, PACTL off, gain1 4, gain2 2 */
    TRY(bk4819_agc_load_defaults(ctx));
    if (cfg->mic_agc) {
        TRY(wr(ctx, BK4819_REG_19, 0x1041u));
    }
    TRY(wr(ctx, BK4819_REG_7D, cfg->mic_sens_word));
    TRY(wr(ctx, BK4819_REG_48, cfg->af_gain_word));
    TRY(bk4819_dtmf_load_coefficients(ctx));
    TRY(wr(ctx, BK4819_REG_1F, cfg->pll_trim));
    TRY(wr(ctx, BK4819_REG_3E, cfg->band_threshold));
    TRY(wr(ctx, BK4819_REG_33, cfg->gpio_state));
    return wr(ctx, BK4819_REG_3F, 0x0000u);
}

int bk4819_init(bk4819_t *ctx) {
    bk4819_init_cfg_t cfg = bk4819_init_cfg_default();
    return bk4819_init_ex(ctx, &cfg);
}

/* Data-driven init lists: a plain write, a masked read-modify-write, or a marker. */
#define OP_DTMF 0xFEu  /* load the 16 DTMF coefficients */
#define OP_DELAY 0xFFu /* delay of `val` ms */
struct init_op {
    uint8_t reg;
    uint16_t val;
    uint16_t mask; /* 0xFFFF = plain write */
};
#define W(r, v) {(r), (v), 0xFFFFu}

static int run_init(bk4819_t *ctx, const struct init_op *ops, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) {
        if (ops[i].reg == OP_DTMF) {
            TRY(bk4819_dtmf_load_coefficients(ctx));
        } else if (ops[i].reg == OP_DELAY) {
            delay_ms(ctx, ops[i].val);
        } else if (ops[i].mask == 0xFFFFu) {
            TRY(wr(ctx, ops[i].reg, ops[i].val));
        } else {
            TRY(bk4819_modify_reg(ctx, ops[i].reg, ops[i].mask, ops[i].val));
        }
    }
    return BK48XX_OK;
}

/* Vendor reference RF_Initial; squelch/AF words are the macros' default constants. */
static const struct init_op init_beken[] = {
    W(0x37, 0x1D0F), W(0x4D, 0xA004), W(0x4E, 0x6F16), W(0x4F, 0x2F2E),
    W(0x78, 0x4746), W(0x13, 0x03BE), W(0x12, 0x037B), W(0x11, 0x027B),
    W(0x10, 0x007A), W(0x14, 0x0019), W(0x49, 0x2A38), W(0x7B, 0x8420),
    W(0x7D, 0xE950), W(0x48, 0xB3BF), W(0x1F, 0x5454), W(0x3E, 0xAAAA)};

/* nicFW data table: 50 ms after the reset pair (OP_DELAY after the first two writes). */
static const struct init_op init_nicfw[] = {
    W(0x37, 0x1D0F), W(0x49, 0x2A38),      W(0x7B, 0x8420), W(0x7D, 0xE94C), W(0x7E, 0x302E),
    W(0x2E, 0x0204), W(0x40, 0x34F1),      W(0x2A, 0x4F18), W(0x28, 0x5638), W(0x29, 0xAB24),
    W(0x31, 0x0000), W(0x47, 0x6040),      W(0x1F, 0xA656), W(0x1E, 0x4C58), W(0x3E, 0xA037),
    W(0x34, 0x0000), W(0x35, 0x0000),      W(0x4D, 0xA029), W(0x4E, 0x6F22), W(0x53, 0xE66E),
    W(0x77, 0x88EF), {OP_DTMF, 0, 0xFFFFu}};

/* RT-470X stock disassembly ("CONFIRMED" order). */
static const struct init_op init_rt470x[] = {
    W(0x37, 0x1D0F), W(0x13, 0x03BE),        W(0x12, 0x037B),
    W(0x11, 0x027B), W(0x10, 0x007A),        W(0x14, 0x0019),
    W(0x49, 0x2A38), W(0x7B, 0x8420),        W(0x7D, 0xE952),
    W(0x48, 0xB3FF), W(0x1E, 0x4C58),        W(0x1F, 0xA656),
    W(0x3E, 0xA037), W(0x3F, 0x07FE),        W(0x2A, 0x7FFF),
    W(0x28, 0x6B00), W(0x53, 0xE678),        W(0x2C, 0x5705),
    W(0x4B, 0x7102), {0x40, 0x04D2, 0x0FFF}, /* keep the top four bits */
    W(0x77, 0x88EF), W(0x26, 0x13A0),        W(0x4E, 0x6F15),
    W(0x4F, 0x3F3E), {OP_DTMF, 0, 0xFFFFu},  W(0x74, 0xFA02),
    W(0x44, 0x8F88), W(0x45, 0x3201),        {0x31, 0x0000, 0x0008}, /* compander off */
    W(0x28, 0x6B38), W(0x29, 0xB4CB)};

int bk4819_init_profile(bk4819_t *ctx, bk4819_init_profile_t profile) {
    switch (profile) {
    case BK4819_INIT_K5:
        return bk4819_init(ctx);
    case BK4819_INIT_BEKEN:
        TRY(bk4819_reset(ctx));
        return run_init(ctx, init_beken, ARRAY_LEN(init_beken));
    case BK4819_INIT_NICFW:
        TRY(bk4819_reset(ctx));
        delay_ms(ctx, 50);
        return run_init(ctx, init_nicfw, ARRAY_LEN(init_nicfw));
    case BK4819_INIT_RT470X:
        TRY(bk4819_reset(ctx));
        return run_init(ctx, init_rt470x, ARRAY_LEN(init_rt470x));
    default:
        return BK48XX_EINVAL;
    }
}

int bk4819_idle(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE);
}

int bk4819_sleep(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    return wr(ctx, BK4819_REG_37, BK4819_POWER_SLEEP);
}

int bk4819_wake(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_37, BK4819_POWER_TX);
}

int bk4819_rx_on(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_37, BK4819_POWER_RX));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    return wr(ctx, BK4819_REG_30, BK4819_MODE_RX);
}

int bk4819_rx_on_af_dac_first(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_37, BK4819_POWER_RX));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_AF_DAC_ONLY));
    return wr(ctx, BK4819_REG_30, BK4819_MODE_RX);
}

int bk4819_tx_on(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_37, BK4819_POWER_TX));
    TRY(wr(ctx, BK4819_REG_52, 0x028Fu)); /* clears a leftover tail request */
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    return wr(ctx, BK4819_REG_30, BK4819_MODE_TX_VOICE);
}

int bk4819_tx_on_af_dac_first(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_37, BK4819_POWER_TX));
    TRY(wr(ctx, BK4819_REG_52, 0x028Fu));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_AF_DAC_ONLY));
    return wr(ctx, BK4819_REG_30, BK4819_MODE_TX_VOICE);
}

int bk4819_enable_tx_link(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_30, BK4819_MODE_TX_TONE);
}

int bk4819_enable_tx_voice(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_30, BK4819_MODE_TX_VOICE);
}

int bk4819_prepare_transmit(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_47, 0x6040u)); /* exit bypass, AF route muted */
    TRY(wr(ctx, BK4819_REG_7E, 0x302Eu));
    TRY(wr(ctx, BK4819_REG_50, 0x3B20u)); /* TX audio unmuted */
    return bk4819_tx_on(ctx);
}

int bk4819_turn_off_tones_turn_on_rx(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_70, 0x0000u));
    TRY(wr(ctx, BK4819_REG_47, 0x6040u));
    TRY(wr(ctx, BK4819_REG_50, 0x3B20u));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    return wr(ctx, BK4819_REG_30, BK4819_MODE_RX);
}

/* ------------------------------------------------------------------------------------------ */
/* Frequency, crystal                                                                          */
/* ------------------------------------------------------------------------------------------ */

int bk4819_set_frequency_word(bk4819_t *ctx, uint32_t word) {
    TRY(wr(ctx, BK4819_REG_38, U16(word & 0xFFFFu)));
    return wr(ctx, BK4819_REG_39, U16(word >> 16));
}

int bk4819_set_frequency(bk4819_t *ctx, uint32_t hz) {
    return bk4819_set_frequency_word(ctx, bk4819_freq_to_word(hz));
}

int bk4819_get_frequency_word(bk4819_t *ctx, uint32_t *word) {
    uint16_t lo, hi;
    if (word == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_38, &lo));
    TRY(bk4819_read_reg(ctx, BK4819_REG_39, &hi));
    *word = ((uint32_t)hi << 16) | lo;
    return BK48XX_OK;
}

int bk4819_tune_rx(bk4819_t *ctx, uint32_t hz) {
    TRY(bk4819_set_frequency(ctx, hz));
    return bk4819_rx_on(ctx);
}

int bk4819_retune_vco_toggle(bk4819_t *ctx, uint32_t hz) {
    uint16_t mode;
    TRY(bk4819_set_frequency(ctx, hz));
    TRY(bk4819_read_reg(ctx, BK4819_REG_30, &mode));
    TRY(wr(ctx, BK4819_REG_30, 0x0000u));
    return wr(ctx, BK4819_REG_30, mode);
}

int bk4819_set_frequency_retrigger(bk4819_t *ctx, uint32_t hz) {
    uint16_t mode;
    TRY(bk4819_set_frequency(ctx, hz));
    TRY(bk4819_read_reg(ctx, BK4819_REG_30, &mode));
    TRY(wr(ctx, BK4819_REG_30, U16(mode & ~BK4819_REG_30_VCO_CALIB_EN_MASK)));
    return wr(ctx, BK4819_REG_30, mode);
}

int bk4819_set_crystal_trim(bk4819_t *ctx, int16_t trim_steps) {
    if (trim_steps < -1000 || trim_steps > 1000) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_3B, bk4819_xtal_trim_word(trim_steps));
}

int bk4819_set_crystal(bk4819_t *ctx, uint32_t xtal_hz) {
    /* {Hz, REG_3B, REG_3C, REG_3D (0 = not written), REG_41 (0 = not written), family}. The
     * pairs satisfy ((REG_3C >> 8) << 16 | REG_3B) * 5 Hz == crystal. */
    static const struct {
        uint32_t hz;
        uint16_t r3b, r3c, r3d, r41;
        bk4819_xtal_family_t fam;
    } tab[] = {{26000000u, 0x5880u, 0x4F88u, 0x0000u, 0x0000u, BK4819_XTAL_FAMILY_26},
               {25600000u, 0x2000u, 0x4E88u, 0x0000u, 0x0000u, BK4819_XTAL_FAMILY_OTHER},
               {13000000u, 0xAC40u, 0x2708u, 0x3555u, 0x81C1u, BK4819_XTAL_FAMILY_26},
               {12800000u, 0x1000u, 0x2708u, 0x3555u, 0x81C1u, BK4819_XTAL_FAMILY_OTHER},
               {19200000u, 0x9800u, 0x3A48u, 0x2E39u, 0x81C2u, BK4819_XTAL_FAMILY_OTHER},
               {38400000u, 0x3000u, 0x75C8u, 0x261Cu, 0x81C5u, BK4819_XTAL_FAMILY_OTHER}};
    size_t i;
    for (i = 0; i < ARRAY_LEN(tab); i++) {
        if (tab[i].hz == xtal_hz) {
            TRY(wr(ctx, BK4819_REG_3B, tab[i].r3b));
            TRY(wr(ctx, BK4819_REG_3C, tab[i].r3c));
            if (tab[i].r3d != 0u) {
                TRY(wr(ctx, BK4819_REG_3D, tab[i].r3d));
            }
            if (tab[i].r41 != 0u) {
                TRY(wr(ctx, BK4819_REG_41, tab[i].r41));
            }
            ctx->xtal_family = tab[i].fam;
            return BK48XX_OK;
        }
    }
    return BK48XX_EINVAL;
}

int bk4819_set_band_threshold(bk4819_t *ctx, uint16_t threshold) {
    return wr(ctx, BK4819_REG_3E, threshold);
}

/* ------------------------------------------------------------------------------------------ */
/* Filters, modulation, AF                                                                     */
/* ------------------------------------------------------------------------------------------ */

uint16_t bk4819_reg43_word(uint8_t rf, uint8_t weak, uint8_t lpf2, uint8_t bw_mode,
                           bool demod_gain_6db) {
    unsigned w = ((unsigned)(rf & 7u) << 12) | ((unsigned)(weak & 7u) << 9) |
                 ((unsigned)(lpf2 & 7u) << 6) | ((unsigned)(bw_mode & 3u) << 4) | 0x0008u;
    if (demod_gain_6db) {
        w |= 0x0004u;
    }
    return U16(w);
}

int bk4819_set_filter_word(bk4819_t *ctx, uint16_t reg43) {
    return wr(ctx, BK4819_REG_43, reg43);
}

int bk4819_set_filter_bandwidth(bk4819_t *ctx, bk4819_bandwidth_t bw) {
    return wr(ctx, BK4819_REG_43, bw == BK4819_BW_WIDE ? 0x3028u : 0x4048u);
}

int bk4819_set_bandwidth_mode(bk4819_t *ctx, uint8_t bw_mode) {
    return bk4819_modify_reg(ctx, BK4819_REG_43, BK4819_REG_43_BW_MODE_MASK,
                             U16((unsigned)(bw_mode & 3u) << BK4819_REG_43_BW_MODE_SHIFT));
}

uint16_t bk4819_reg43_for_step(uint16_t step_10hz) {
    if (step_10hz <= 250u) {
        return 0x0058u;
    }
    if (step_10hz <= 500u) {
        return 0x2458u;
    }
    if (step_10hz <= 625u) {
        return 0x4858u;
    }
    if (step_10hz <= 1000u) {
        return 0x6C48u;
    }
    if (step_10hz <= 1250u) {
        return 0x7F08u;
    }
    return 0x3628u;
}

int bk4819_set_af_route(bk4819_t *ctx, bk4819_af_route_t route) {
    if ((unsigned)route > 15u) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_47, bk4819_af_route_word(route));
}

int bk4819_af_mute(bk4819_t *ctx, bool mute) {
    return bk4819_set_af_route(ctx, mute ? BK4819_AF_MUTE : BK4819_AF_FM);
}

int bk4819_set_af_dac(bk4819_t *ctx, bool enable) {
    return set_bits(ctx, BK4819_REG_30, BK4819_REG_30_AF_DAC_EN_MASK, enable);
}

int bk4819_set_modulation(bk4819_t *ctx, bk4819_modulation_t mod) {
    bk4819_af_route_t route;
    switch (mod) {
    case BK4819_MOD_FM:
        route = BK4819_AF_FM;
        break;
    case BK4819_MOD_AM:
        route = BK4819_AF_AM;
        break;
    case BK4819_MOD_USB:
        route = BK4819_AF_USB;
        break;
    case BK4819_MOD_BYP:
        route = BK4819_AF_BYPASS;
        break;
    case BK4819_MOD_RAW:
        route = BK4819_AF_RAW;
        break;
    default:
        return BK48XX_EINVAL;
    }
    TRY(bk4819_set_af_route(ctx, route));
    TRY(bk4819_modify_reg(ctx, BK4819_REG_48, BK4819_REG_48_AF_DAC_GAIN_MASK, 0x000Fu));
    TRY(wr(ctx, BK4819_REG_3D, mod == BK4819_MOD_USB ? 0x0000u : 0x2AABu));
    return set_bits(ctx, BK4819_REG_73, BK4819_REG_73_AFC_DISABLE_MASK, mod != BK4819_MOD_FM);
}

int bk4819_enter_bypass(bk4819_t *ctx) {
    uint16_t v;
    TRY(bk4819_read_reg(ctx, BK4819_REG_47, &v));
    TRY(wr(ctx, BK4819_REG_47, U16(v | 0x0903u)));
    TRY(bk4819_read_reg(ctx, BK4819_REG_7E, &v));
    return wr(ctx, BK4819_REG_7E, U16(v & 0xFFC7u));
}

int bk4819_exit_bypass(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_47, 0x6040u));
    return wr(ctx, BK4819_REG_7E, 0x302Eu);
}

int bk4819_set_flat_audio(bk4819_t *ctx, bool enable) {
    TRY(bk4819_modify_reg(ctx, BK4819_REG_2B, 0x0707u, enable ? 0x0707u : 0x0000u));
    TRY(bk4819_modify_reg(ctx, BK4819_REG_31, 0x000Cu, 0x0000u)); /* compander and VOX off */
    TRY(bk4819_modify_reg(ctx, BK4819_REG_47, 0x0001u, enable ? 0x0001u : 0x0000u));
    TRY(bk4819_modify_reg(ctx, BK4819_REG_4B, 0x0020u, enable ? 0x0020u : 0x0000u));
    TRY(bk4819_modify_reg(ctx, BK4819_REG_50, 0x8000u, 0x0000u));
    TRY(bk4819_modify_reg(ctx, BK4819_REG_70, 0x8080u, 0x0000u));
    return bk4819_modify_reg(ctx, BK4819_REG_7E, 0x003Fu, enable ? 0x0000u : 0x002Eu);
}

int bk4819_set_if_word(bk4819_t *ctx, uint16_t word) {
    return wr(ctx, BK4819_REG_3D, word);
}

int bk4819_set_af_gain(bk4819_t *ctx, uint8_t gain1, uint8_t gain2, uint8_t dac) {
    if (gain1 > 3u || gain2 > 63u || dac > 15u) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_48,
              U16(0xB000u | ((unsigned)gain1 << 10) | ((unsigned)gain2 << 4) | dac));
}

uint8_t bk4819_af_gain2_code_from_db_x2(int db_x2) {
    int code = 52 + db_x2;
    if (code < 1) {
        code = 1;
    }
    if (code > 63) {
        code = 63;
    }
    return (uint8_t)code;
}

int bk4819_set_rx_af_filters(bk4819_t *ctx, bool hpf300_off, bool lpf3k_off, bool deemph_off) {
    unsigned v =
        (hpf300_off ? 0x0400u : 0u) | (lpf3k_off ? 0x0200u : 0u) | (deemph_off ? 0x0100u : 0u);
    return bk4819_modify_reg(ctx, BK4819_REG_2B, 0x0700u, U16(v));
}

int bk4819_set_tx_af_filters(bk4819_t *ctx, bool hpf300_off, bool lpf1_off, bool preemph_off) {
    unsigned v =
        (hpf300_off ? 0x0004u : 0u) | (lpf1_off ? 0x0002u : 0u) | (preemph_off ? 0x0001u : 0u);
    return bk4819_modify_reg(ctx, BK4819_REG_2B, 0x0007u, U16(v));
}

int bk4819_set_af_response(bk4819_t *ctx, bool tx, int8_t db) {
    /* Index = db + 3 (-3..+4 dB). 300 Hz pairs; 0 dB = reset values. */
    static const uint16_t a[8] = {0x935A, 0x920B, 0x91C1, 0x9009, 0x8F90, 0x8F46, 0x8ED8, 0x8D8F};
    static const uint16_t b[8] = {0x2EFF, 0x3010, 0x3040, 0x31A9, 0x31F3, 0x31E7, 0x3232, 0x3359};
    /* 3 kHz word, 0 = not available for that step. */
    static const uint16_t k3[8] = {0, 0, 0xFA02, 0xF50B, 0xE61C, 0xDF22, 0xD42D, 0xCC35};
    unsigned i;
    if (db < -3 || db > 4) {
        return BK48XX_EINVAL;
    }
    i = (unsigned)(db + 3);
    TRY(wr(ctx, tx ? BK4819_REG_44 : BK4819_REG_54, a[i]));
    TRY(wr(ctx, tx ? BK4819_REG_45 : BK4819_REG_55, b[i]));
    if (k3[i] != 0u) {
        TRY(wr(ctx, tx ? BK4819_REG_74 : BK4819_REG_75, k3[i]));
    }
    return BK48XX_OK;
}

/* ------------------------------------------------------------------------------------------ */
/* TX audio, deviation, PA                                                                     */
/* ------------------------------------------------------------------------------------------ */

int bk4819_set_mic_gain(bk4819_t *ctx, uint8_t level) {
    if (level > 31u) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_7D, U16(0xE940u | level));
}

int bk4819_set_mic_agc(bk4819_t *ctx, bool enable) {
    return set_bits(ctx, BK4819_REG_19, BK4819_REG_19_MIC_AGC_DISABLE_MASK, !enable);
}

int bk4819_set_alc(bk4819_t *ctx, bool enable) {
    return set_bits(ctx, BK4819_REG_4B, BK4819_REG_4B_ALC_DISABLE_MASK, !enable);
}

int bk4819_set_tx_deviation(bk4819_t *ctx, uint16_t dev12) {
    if (dev12 > 0x0FFFu) {
        return BK48XX_EINVAL;
    }
    return bk4819_modify_reg(ctx, BK4819_REG_40, 0x1FFFu, U16(0x1000u | dev12));
}

int bk4819_tx_audio_mute(bk4819_t *ctx, bool mute) {
    return wr(ctx, BK4819_REG_50, mute ? 0xBB20u : 0x3B20u);
}

uint16_t bk4819_compander_word(uint8_t ratio, uint8_t zero_db, uint8_t noise) {
    return U16(((unsigned)(ratio & 3u) << 14) | ((unsigned)(zero_db & 0x7Fu) << 7) |
               (noise & 0x7Fu));
}

int bk4819_set_compander(bk4819_t *ctx, uint8_t mode) {
    if (mode > 3u) {
        return BK48XX_EINVAL;
    }
    if (mode == 0u) {
        return set_bits(ctx, BK4819_REG_31, BK4819_REG_31_COMPANDER_EN_MASK, false);
    }
    /* TX compressor 2:1, RX expander 1:2, 0 dB point 86, noise points 64 / 56 (vendor defaults) */
    TRY(wr(ctx, BK4819_REG_29, bk4819_compander_word((mode & 1u) != 0u ? 2u : 0u, 86, 64)));
    TRY(wr(ctx, BK4819_REG_28, bk4819_compander_word((mode & 2u) != 0u ? 1u : 0u, 86, 56)));
    return set_bits(ctx, BK4819_REG_31, BK4819_REG_31_COMPANDER_EN_MASK, true);
}

uint16_t bk4819_pa_word(uint8_t bias, uint8_t gain) {
    return U16(((unsigned)bias << 8) | 0x80u | (gain & 0x3Fu));
}

uint8_t bk4819_pa_gain_for_word(uint32_t freq_word) {
    return bk4819_word_is_uhf(freq_word) ? 0x22u : 0x08u;
}

int bk4819_set_pa(bk4819_t *ctx, uint8_t bias, uint32_t freq_word) {
    return wr(ctx, BK4819_REG_36, bk4819_pa_word(bias, bk4819_pa_gain_for_word(freq_word)));
}

int bk4819_set_pa_raw(bk4819_t *ctx, uint16_t reg36) {
    return wr(ctx, BK4819_REG_36, reg36);
}

int16_t bk4819_pa_power_cdbm(uint8_t gain1, uint8_t gain2) {
    /* Vendor table: rows gain2 = 7..0, columns gain1 = 7..0, in 0.01 dBm. */
    static const int16_t t[8][8] = {{726, 701, 667, 617, 539, 410, 152, -502},
                                    {638, 608, 567, 606, 412, 253, -72, -945},
                                    {565, 530, 482, 413, 303, 118, -258, -1340},
                                    {501, 462, 408, 330, 208, 1, -416, -1690},
                                    {419, 373, 311, 221, 84, -148, -611, -2050},
                                    {260, 204, 124, 13, -156, -425, -950, -2290},
                                    {104, 35, -63, -198, -390, -680, -1230, -2370},
                                    {-70, -151, -265, -416, -620, -935, -1490, -2430}};
    if (gain1 > 7u || gain2 > 7u) {
        return 0;
    }
    return t[7u - gain2][7u - gain1];
}

/* Linear interpolation y0 + (y1 - y0) * (x - x0) / (x1 - x0) without 64-bit math. */
static int32_t lerp(uint32_t x, uint32_t x0, uint32_t x1, int32_t y0, int32_t y1) {
    uint32_t span = x1 - x0;
    uint32_t d = x - x0;
    while (span > 0x7FFFFFu) {
        span >>= 1;
        d >>= 1;
    }
    if (span == 0u) {
        return y0;
    }
    return y0 + (y1 - y0) * (int32_t)d / (int32_t)span;
}

/* NOVEL: plain piecewise-linear bias interpolation. */
uint8_t bk4819_pa_bias_interpolate(uint32_t f, uint32_t f_lo, uint32_t f_mid, uint32_t f_hi,
                                   uint8_t b_lo, uint8_t b_mid, uint8_t b_hi) {
    int32_t v;
    if (f <= f_lo) {
        return b_lo;
    }
    if (f >= f_hi) {
        return b_hi;
    }
    if (f <= f_mid) {
        v = lerp(f, f_lo, f_mid, b_lo, b_mid);
    } else {
        v = lerp(f, f_mid, f_hi, b_mid, b_hi);
    }
    return (uint8_t)(v < 0 ? 0 : (v > 255 ? 255 : v));
}

/* ------------------------------------------------------------------------------------------ */
/* Squelch, RSSI, noise, glitch                                                                */
/* ------------------------------------------------------------------------------------------ */

bk4819_squelch_cfg_t bk4819_squelch_cfg_default(void) {
    bk4819_squelch_cfg_t c;
    c.open_rssi = 72;
    c.close_rssi = 70;
    c.open_noise = 46;
    c.close_noise = 47;
    c.open_glitch = 8;
    c.close_glitch = 32;
    return c;
}

bk4819_squelch_cfg_t bk4819_squelch_cfg_off(void) {
    bk4819_squelch_cfg_t c;
    c.open_rssi = 0;
    c.close_rssi = 0;
    c.open_noise = 127;
    c.close_noise = 127;
    c.open_glitch = 255;
    c.close_glitch = 255;
    return c;
}

int bk4819_set_squelch_thresholds(bk4819_t *ctx, const bk4819_squelch_cfg_t *cfg) {
    if (cfg == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_70, 0x0000u));
    TRY(wr(ctx, BK4819_REG_4D, U16(0xA000u | cfg->close_glitch)));
    TRY(wr(ctx, BK4819_REG_4E, U16(0x6F00u | cfg->open_glitch)));
    TRY(wr(ctx, BK4819_REG_4F,
           U16(((unsigned)(cfg->close_noise & 0x7Fu) << 8) | (cfg->open_noise & 0x7Fu))));
    TRY(wr(ctx, BK4819_REG_78, U16(((unsigned)cfg->open_rssi << 8) | cfg->close_rssi)));
    return wr(ctx, BK4819_REG_47, 0x6040u);
}

int bk4819_setup_squelch(bk4819_t *ctx, const bk4819_squelch_cfg_t *cfg) {
    TRY(bk4819_set_squelch_thresholds(ctx, cfg));
    return bk4819_rx_on(ctx);
}

int bk4819_set_squelch_delays(bk4819_t *ctx, uint8_t open_delay, uint8_t close_delay) {
    if (open_delay > 7u || close_delay > 3u) {
        return BK48XX_EINVAL;
    }
    return bk4819_modify_reg(ctx, BK4819_REG_4E,
                             BK4819_REG_4E_SQ_OPEN_DELAY_MASK | BK4819_REG_4E_SQ_CLOSE_DELAY_MASK,
                             U16(((unsigned)open_delay << BK4819_REG_4E_SQ_OPEN_DELAY_SHIFT) |
                                 ((unsigned)close_delay << BK4819_REG_4E_SQ_CLOSE_DELAY_SHIFT)));
}

int bk4819_set_squelch_mode(bk4819_t *ctx, uint8_t mode_byte) {
    return bk4819_modify_reg(ctx, BK4819_REG_77, BK4819_REG_77_SQ_MODE_MASK,
                             U16((unsigned)mode_byte << BK4819_REG_77_SQ_MODE_SHIFT));
}

int bk4819_read_status(bk4819_t *ctx, uint16_t *status) {
    if (status == NULL) {
        return BK48XX_EINVAL;
    }
    return bk4819_read_reg(ctx, BK4819_REG_0C, status);
}

int bk4819_squelch_is_open(bk4819_t *ctx, bool *open) {
    uint16_t v;
    if (open == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0C, &v));
    *open = (v & BK4819_REG_0C_SQUELCH_MASK) != 0u;
    return BK48XX_OK;
}

int bk4819_read_rssi(bk4819_t *ctx, uint16_t *raw) {
    uint16_t v;
    if (raw == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_67, &v));
    *raw = U16(v & BK4819_REG_67_RSSI_MASK);
    return BK48XX_OK;
}

int bk4819_read_noise(bk4819_t *ctx, uint8_t *noise) {
    uint16_t v;
    if (noise == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_65, &v));
    *noise = (uint8_t)(v & BK4819_REG_65_EX_NOISE_MASK);
    return BK48XX_OK;
}

int bk4819_read_glitch(bk4819_t *ctx, uint8_t *glitch) {
    uint16_t v;
    if (glitch == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_63, &v));
    *glitch = (uint8_t)(v & BK4819_REG_63_GLITCH_MASK);
    return BK48XX_OK;
}

int bk4819_read_voice_amplitude(bk4819_t *ctx, uint16_t *amp) {
    uint16_t v;
    if (amp == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_64, &v));
    *amp = U16(v & 0x7FFFu);
    return BK48XX_OK;
}

int bk4819_read_af_level(bk4819_t *ctx, uint8_t *db) {
    uint16_t v;
    if (db == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_6F, &v));
    *db = (uint8_t)(v & BK4819_REG_6F_AF_AMP_DB_MASK);
    return BK48XX_OK;
}

uint16_t bk4819_dbm_x2_to_rssi(int dbm_x2) {
    int raw = dbm_x2 + 320;
    if (raw < 0) {
        raw = 0;
    }
    if (raw > 511) {
        raw = 511;
    }
    return U16(raw);
}

int bk4819_wait_settled(bk4819_t *ctx, uint16_t max_polls) {
    uint16_t i;
    for (i = 0; i < max_polls; i++) {
        uint8_t g;
        TRY(bk4819_read_glitch(ctx, &g));
        if (g < 255u) {
            return BK48XX_OK;
        }
        bk48xx_delay_us(ctx->hal, 100u);
    }
    return BK48XX_ETIMEOUT;
}

/* ------------------------------------------------------------------------------------------ */
/* AGC                                                                                         */
/* ------------------------------------------------------------------------------------------ */

uint16_t bk4819_agc_gain_word(uint8_t lna_short, uint8_t lna, uint8_t mixer, uint8_t pga) {
    return U16(((unsigned)(lna_short & 3u) << 8) | ((unsigned)(lna & 7u) << 5) |
               ((unsigned)(mixer & 3u) << 3) | (pga & 7u));
}

int bk4819_agc_word_attenuation_db(uint16_t word) {
    /* Vendor scale (C018), code -> dB. */
    static const int8_t lna_short[4] = {-19, -16, -11, 0};
    static const int8_t lna[8] = {-24, -19, -14, -9, -6, -4, -2, 0};
    static const int8_t mixer[4] = {-8, -6, -3, 0};
    static const int8_t pga[8] = {-33, -27, -21, -15, -9, -6, -3, 0};
    return lna_short[(word >> 8) & 3u] + lna[(word >> 5) & 7u] + mixer[(word >> 3) & 3u] +
           pga[word & 7u];
}

int bk4819_agc_set_table_entry(bk4819_t *ctx, int8_t index, uint16_t word) {
    uint8_t reg;
    switch (index) {
    case 3:
        reg = BK4819_REG_13;
        break;
    case 2:
        reg = BK4819_REG_12;
        break;
    case 1:
        reg = BK4819_REG_11;
        break;
    case 0:
        reg = BK4819_REG_10;
        break;
    case -1:
        reg = BK4819_REG_14;
        break;
    default:
        return BK48XX_EINVAL;
    }
    return wr(ctx, reg, word);
}

int bk4819_agc_set_thresholds(bk4819_t *ctx, uint8_t lo_sel, uint8_t high_db, uint8_t low_db) {
    if (lo_sel > 3u || high_db > 127u || low_db > 127u) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_49,
              U16(((unsigned)lo_sel << 14) | ((unsigned)high_db << 7) | low_db));
}

/* Bits 15:12 of REG_7E: fix-mode flag and index. */
#define AGC_FIELD 0xF000u

int bk4819_set_agc(bk4819_t *ctx, bool enable) {
    uint16_t v;
    TRY(bk4819_read_reg(ctx, BK4819_REG_7E, &v));
    if (((v & BK4819_REG_7E_AGC_FIX_MODE_MASK) == 0u) == enable) {
        return BK48XX_OK; /* already in the requested mode: skip the write */
    }
    v = U16((v & ~AGC_FIELD) | (enable ? 0u : BK4819_REG_7E_AGC_FIX_MODE_MASK) | (3u << 12));
    return wr(ctx, BK4819_REG_7E, v);
}

int bk4819_set_agc_fixed_index(bk4819_t *ctx, int8_t index) {
    unsigned enc;
    if (index < -4 || index > 3) {
        return BK48XX_EINVAL;
    }
    enc = (unsigned)(index < 0 ? 8 + index : index);
    return bk4819_modify_reg(ctx, BK4819_REG_7E, AGC_FIELD, U16(0x8000u | (enc << 12)));
}

/* hawk5 manual gain table: attenuation 0..84 dB. */
static const uint16_t agc_manual_word[31] = {0x3FF, 0x3F7, 0x3EF, 0x3E7, 0x3E6, 0x3E5, 0x3E4, 0x3D3,
                                             0x3B3, 0x3C3, 0x3B2, 0x3C2, 0x3B1, 0x3F0, 0x3E8, 0x390,
                                             0x3A0, 0x368, 0x360, 0x348, 0x2A0, 0x301, 0x20A, 0x248,
                                             0x10A, 0x201, 0x109, 0x200, 0x001, 0x100, 0x000};
static const uint8_t agc_manual_db[31] = {0,  3,  6,  8,  11, 14, 17, 20, 22, 25, 28,
                                          31, 34, 36, 39, 42, 45, 48, 50, 53, 56, 59,
                                          62, 64, 67, 70, 73, 76, 78, 81, 84};

uint8_t bk4819_agc_manual_gain_db(uint8_t gain_index) {
    return (gain_index >= 1u && gain_index <= 31u) ? agc_manual_db[gain_index - 1u] : 0u;
}

int bk4819_set_agc_manual_gain(bk4819_t *ctx, uint8_t gain_index) {
    uint16_t v;
    if (gain_index > 31u) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_7E, &v));
    v = U16((v & ~AGC_FIELD) | (gain_index != 0u ? 0x8000u : 0u) | (3u << 12) | (5u << 3) | 6u);
    TRY(wr(ctx, BK4819_REG_7E, v));
    TRY(wr(ctx, BK4819_REG_13, gain_index == 0u ? 0x03BEu : agc_manual_word[gain_index - 1u]));
    TRY(wr(ctx, BK4819_REG_12, 0x037Cu));
    TRY(wr(ctx, BK4819_REG_11, 0x027Bu));
    TRY(wr(ctx, BK4819_REG_10, 0x007Au));
    TRY(wr(ctx, BK4819_REG_14, 0x0019u));
    TRY(wr(ctx, BK4819_REG_49, 0x2A38u));
    return wr(ctx, BK4819_REG_7B, 0x8420u);
}

/* AM-fix table: REG_13 word and dB label in egzumer's scale (entry 0 = stock word). */
static const struct {
    uint16_t reg;
    int8_t db;
} am_table[43] = {{0x03BE, -7},  {0x0000, -93}, {0x0008, -91}, {0x0010, -88}, {0x0001, -87},
                  {0x0009, -85}, {0x0011, -82}, {0x0002, -81}, {0x000A, -79}, {0x0012, -76},
                  {0x0003, -75}, {0x000B, -73}, {0x0013, -70}, {0x0004, -69}, {0x000C, -67},
                  {0x000D, -64}, {0x001C, -61}, {0x001D, -58}, {0x001E, -55}, {0x001F, -52},
                  {0x003E, -50}, {0x003F, -47}, {0x005E, -45}, {0x005F, -42}, {0x007E, -40},
                  {0x007F, -37}, {0x009F, -34}, {0x00BF, -32}, {0x00DF, -30}, {0x00FF, -28},
                  {0x01DF, -26}, {0x01FF, -24}, {0x02BF, -23}, {0x02DF, -21}, {0x02FF, -19},
                  {0x035E, -17}, {0x035F, -14}, {0x037E, -12}, {0x037F, -9},  {0x038F, -6},
                  {0x03BF, -4},  {0x03DF, -2},  {0x03FF, 0}};

void bk4819_am_fix_reset(bk4819_am_fix_t *st) {
    st->index = 0;
    st->prev_rssi = 0;
    st->hold = 0;
}

uint16_t bk4819_am_fix_step(bk4819_am_fix_t *st, uint16_t rssi_raw) {
    /* Target -89 dBm = (-89 + 160) * 2 = 142 raw counts. */
    int rssi = rssi_raw;
    int diff;
    unsigned idx = st->index;
    if (st->prev_rssi > 0u) {
        rssi = (rssi + st->prev_rssi) / 2;
    }
    st->prev_rssi = U16(rssi);
    diff = (rssi - 142) / 2;
    if (diff > 0) {
        unsigned old = idx;
        if (diff >= 10) {
            int want = am_table[idx].db - diff + 8;
            while (idx > 1u && am_table[idx].db > want) {
                idx--;
            }
        } else if (idx > 1u) {
            idx--;
        }
        if (idx < 1u) {
            idx = 1u;
        }
        if (idx != old) {
            st->hold = 30;
        }
    }
    if (diff >= -6) {
        st->hold = 30;
    }
    if (st->hold > 0u) {
        st->hold--;
    }
    if (st->hold == 0u && idx < ARRAY_LEN(am_table) - 1u) {
        idx++;
    }
    st->index = (uint8_t)idx;
    return am_table[idx].reg;
}

int bk4819_am_fix_tick(bk4819_t *ctx, bk4819_am_fix_t *st) {
    uint16_t rssi;
    if (st == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_rssi(ctx, &rssi));
    return wr(ctx, BK4819_REG_13, bk4819_am_fix_step(st, rssi));
}

/* ------------------------------------------------------------------------------------------ */
/* AFC                                                                                         */
/* ------------------------------------------------------------------------------------------ */

int bk4819_set_afc_enable(bk4819_t *ctx, bool enable) {
    return set_bits(ctx, BK4819_REG_73, BK4819_REG_73_AFC_DISABLE_MASK, !enable);
}

int bk4819_set_afc_range(bk4819_t *ctx, uint8_t level) {
    if (level > 8u) {
        return BK48XX_EINVAL;
    }
    if (level == 0u) {
        return bk4819_set_afc_enable(ctx, false);
    }
    return bk4819_modify_reg(ctx, BK4819_REG_73,
                             BK4819_REG_73_AFC_RANGE_MASK | BK4819_REG_73_AFC_DISABLE_MASK,
                             U16((8u - level) << BK4819_REG_73_AFC_RANGE_SHIFT));
}

int bk4819_read_afc_offset(bk4819_t *ctx, int16_t *raw) {
    uint16_t v;
    if (raw == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_6D, &v));
    *raw = (int16_t)v;
    return BK48XX_OK;
}

/* ------------------------------------------------------------------------------------------ */
/* Tone / CTCSS words                                                                          */
/* ------------------------------------------------------------------------------------------ */

uint16_t bk4819_tone_word_dhz(uint32_t f_dhz, bk4819_xtal_family_t fam) {
    /* round(f_dhz * 1.032444) = f + round(f * 0.032444); family OTHER: 1.048576 */
    uint32_t frac = fam == BK4819_XTAL_FAMILY_26 ? 32444u : 48576u;
    uint32_t w;
    if (f_dhz > 70000u) {
        return 0xFFFFu;
    }
    w = f_dhz + (f_dhz * frac + 500000u) / 1000000u;
    return w > 0xFFFFu ? 0xFFFFu : U16(w);
}

uint16_t bk4819_tone_word_hz(uint32_t hz) {
    return bk4819_tone_word_dhz(hz > 7000u ? 70000u : hz * 10u, BK4819_XTAL_FAMILY_26);
}

uint16_t bk4819_ctcss_word_dhz(uint32_t f_dhz, bk4819_xtal_family_t fam) {
    /* round(f_dhz * 2.064888) = 2 f + round(f * 0.064888); family OTHER: 2.097152 */
    uint32_t frac = fam == BK4819_XTAL_FAMILY_26 ? 64888u : 97152u;
    uint32_t w;
    if (f_dhz > 4000u) {
        return 0x1FFFu;
    }
    w = 2u * f_dhz + (f_dhz * frac + 500000u) / 1000000u;
    return w > 0x1FFFu ? 0x1FFFu : U16(w);
}

uint16_t bk4819_ctcss_tail_detect_word(uint32_t f_hz, bk4819_xtal_family_t fam) {
    uint32_t num = fam == BK4819_XTAL_FAMILY_26 ? 25391u : 25000u;
    if (f_hz == 0u) {
        return 0;
    }
    return U16((2u * num + f_hz) / (2u * f_hz));
}

/* ------------------------------------------------------------------------------------------ */
/* CTCSS                                                                                       */
/* ------------------------------------------------------------------------------------------ */

const uint16_t bk4819_ctcss_tones_dhz[BK4819_CTCSS_TONE_COUNT] = {
    670,  693,  719,  744,  770,  797,  825,  854,  885,  915,  948,  974,  1000,
    1035, 1072, 1109, 1148, 1188, 1230, 1273, 1318, 1365, 1413, 1462, 1514, 1567,
    1598, 1622, 1655, 1679, 1713, 1738, 1773, 1799, 1835, 1862, 1899, 1928, 1966,
    1995, 2035, 2065, 2107, 2181, 2257, 2291, 2336, 2418, 2503, 2541};

uint16_t bk4819_ctcss_snap_dhz(uint16_t dhz) {
    size_t i;
    uint16_t best = bk4819_ctcss_tones_dhz[0];
    unsigned best_d = 0xFFFFu;
    for (i = 0; i < BK4819_CTCSS_TONE_COUNT; i++) {
        unsigned t = bk4819_ctcss_tones_dhz[i];
        unsigned d = t > dhz ? t - dhz : dhz - t;
        if (d < best_d) {
            best_d = d;
            best = bk4819_ctcss_tones_dhz[i];
        }
    }
    return best;
}

uint16_t bk4819_ctcss_counts_to_dhz(uint16_t counts) {
    /* 10 / 20.64888 = 0.484289 dHz per count */
    return U16(((uint32_t)(counts & 0x1FFFu) * 484289u + 500000u) / 1000000u); /* 13-bit field */
}

static int ctcss_write_ctc1(bk4819_t *ctx, uint16_t f_dhz) {
    return wr(ctx, BK4819_REG_07, bk4819_ctcss_word_dhz(f_dhz, ctx->xtal_family));
}

static int ctcss_write_tail_detect(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_07,
              U16(0x2000u | bk4819_ctcss_tail_detect_word(55u, ctx->xtal_family)));
}

int bk4819_ctcss_tx_setup(bk4819_t *ctx, uint16_t f_dhz, uint8_t level) {
    if (level > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_51, U16(0x9000u | level)));
    return ctcss_write_ctc1(ctx, f_dhz);
}

int bk4819_ctcss_rx_setup(bk4819_t *ctx, uint16_t f_dhz, uint8_t level) {
    TRY(bk4819_ctcss_tx_setup(ctx, f_dhz, level));
    return ctcss_write_tail_detect(ctx);
}

int bk4819_ctcss_rx_setup_no_tone(bk4819_t *ctx, uint8_t level) {
    return bk4819_ctcss_rx_setup(ctx, 670, level);
}

int bk4819_ctcss_1050_detect_setup(bk4819_t *ctx, uint8_t level) {
    if (level > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_51, U16(0x9400u | level)));
    return ctcss_write_ctc1(ctx, 2625); /* 1050 / 4 Hz */
}

int bk4819_subtone_disable(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_51, 0x0000u);
}

int bk4819_set_ctcss_thresholds(bk4819_t *ctx, uint8_t found, uint8_t lost, bool pct_mode) {
    if (found > 63u || lost > 63u) {
        return BK48XX_EINVAL;
    }
    return bk4819_modify_reg(ctx, BK4819_REG_52,
                             BK4819_REG_52_THR_MODE_MASK | BK4819_REG_52_CTC_FOUND_THR_MASK |
                                 BK4819_REG_52_CTC_LOST_THR_MASK,
                             U16((pct_mode ? BK4819_REG_52_THR_MODE_MASK : 0u) |
                                 ((unsigned)found << BK4819_REG_52_CTC_FOUND_THR_SHIFT) | lost));
}

int bk4819_tail_clear(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_52, 0x028Fu);
}

int bk4819_tail_tx(bk4819_t *ctx, bk4819_tail_kind_t kind, uint8_t level) {
    unsigned mode;
    if (level > 127u) {
        return BK48XX_EINVAL;
    }
    switch (kind) {
    case BK4819_TAIL_TONE55:
        /* 55 Hz * 20.64888 = 1135.7 written as 1135 by every BK4819 source (C016): not rounded */
        TRY(wr(ctx, BK4819_REG_07, 0x046Fu));
        return wr(ctx, BK4819_REG_51, U16(0x9000u | level));
    case BK4819_TAIL_DCS_134_4:
        TRY(wr(ctx, BK4819_REG_52, 0x828Fu));
        return wr(ctx, BK4819_REG_51, U16(0x8000u | level));
    case BK4819_TAIL_PHASE_120:
        mode = 1;
        break;
    case BK4819_TAIL_PHASE_180:
        mode = 2;
        break;
    case BK4819_TAIL_PHASE_240:
        mode = 3;
        break;
    default:
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_52, U16(0x028Fu | 0x8000u | (mode << 13)));
}

int bk4819_subtone_scan_arm(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_51, 0x0300u);
}

int bk4819_ctcss_scan_result(bk4819_t *ctx, bool snap, bool *found, uint16_t *dhz) {
    uint16_t v;
    if (found == NULL || dhz == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_68, &v));
    *found = (v & BK4819_REG_68_CTCSS_SCAN_BUSY_MASK) == 0u;
    *dhz = 0;
    if (*found) {
        uint16_t t = bk4819_ctcss_counts_to_dhz(U16(v & BK4819_REG_68_CTCSS_FREQ_MASK));
        *dhz = snap ? bk4819_ctcss_snap_dhz(t) : t;
    }
    return BK48XX_OK;
}

/* ------------------------------------------------------------------------------------------ */
/* CDCSS                                                                                       */
/* ------------------------------------------------------------------------------------------ */

/* The 104 standard DCS codes as decimal-digit octal numbers. */
static const uint16_t dcs_codes[104] = {
    23,  25,  26,  31,  32,  36,  43,  47,  51,  53,  54,  65,  71,  72,  73,  74,  114, 115,
    116, 122, 125, 131, 132, 134, 143, 145, 152, 155, 156, 162, 165, 172, 174, 205, 212, 223,
    225, 226, 243, 244, 245, 246, 251, 252, 255, 261, 263, 265, 266, 271, 274, 306, 311, 315,
    325, 331, 332, 343, 346, 351, 356, 364, 365, 371, 411, 412, 413, 423, 431, 432, 445, 446,
    452, 454, 455, 462, 464, 465, 466, 503, 506, 516, 523, 526, 532, 546, 565, 606, 612, 624,
    627, 631, 632, 654, 662, 664, 703, 712, 723, 731, 732, 734, 743, 754};

uint16_t bk4819_dcs_code9_from_octal(uint16_t octal_digits) {
    unsigned h = octal_digits / 100u, t = (octal_digits / 10u) % 10u, o = octal_digits % 10u;
    if (octal_digits > 777u || h > 7u || t > 7u || o > 7u) {
        return 0xFFFFu;
    }
    return U16((h << 6) | (t << 3) | o);
}

uint32_t bk4819_dcs_codeword(uint16_t code9, bool inverted) {
    /* K5 stock form of the (23,12) Golay parity: 12 shift steps with generator 0x08EA. */
    uint32_t d = 0x800u | (code9 & 0x1FFu);
    uint32_t w = d;
    uint32_t word;
    unsigned i;
    for (i = 0; i < 12u; i++) {
        w <<= 1;
        if ((w & 0x1000u) != 0u) {
            w ^= 0x08EAu;
        }
    }
    word = d | ((w & 0x0FFEu) << 11);
    return inverted ? (word ^ 0x7FFFFFu) : word;
}

bool bk4819_dcs_decode_word(uint32_t word, uint16_t *code9) {
    unsigned rot;
    word &= 0x7FFFFFu;
    for (rot = 0; rot < 23u; rot++) {
        if (((word >> 9) & 7u) == 4u) {
            uint16_t c = U16(word & 0x1FFu);
            size_t i;
            for (i = 0; i < ARRAY_LEN(dcs_codes); i++) {
                if (bk4819_dcs_code9_from_octal(dcs_codes[i]) == c) {
                    if (bk4819_dcs_codeword(c, false) == word) {
                        if (code9 != NULL) {
                            *code9 = c;
                        }
                        return true;
                    }
                    break;
                }
            }
        }
        word = ((word >> 1) | ((word & 1u) << 22)) & 0x7FFFFFu;
    }
    return false;
}

int bk4819_dcs_setup(bk4819_t *ctx, uint16_t code9, bool inverted, uint8_t level) {
    uint32_t w;
    if (code9 > 0x1FFu || level > 127u) {
        return BK48XX_EINVAL;
    }
    w = bk4819_dcs_codeword(code9, inverted);
    TRY(wr(ctx, BK4819_REG_51, U16(0x8000u | level)));
    TRY(wr(ctx, BK4819_REG_07, bk4819_ctcss_word_dhz(1344, ctx->xtal_family))); /* 134.4 Hz */
    TRY(wr(ctx, BK4819_REG_08, U16(w & 0xFFFu)));
    return wr(ctx, BK4819_REG_08, U16(0x8000u | ((w >> 12) & 0xFFFu)));
}

int bk4819_dcs_scan_result(bk4819_t *ctx, bool *found, uint32_t *word, bool *bits24) {
    uint16_t hi, lo;
    if (found == NULL || word == NULL || bits24 == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_69, &hi));
    *found = (hi & BK4819_REG_69_CDCSS_SCAN_BUSY_MASK) == 0u;
    *word = 0;
    *bits24 = false;
    if (*found) {
        TRY(bk4819_read_reg(ctx, BK4819_REG_6A, &lo));
        *word = ((uint32_t)(hi & BK4819_REG_69_CDCSS_HI12_MASK) << 12) |
                (lo & BK4819_REG_6A_CDCSS_LO12_MASK);
        *bits24 = (hi & BK4819_REG_69_CDCSS_24BIT_MASK) != 0u;
    }
    return BK48XX_OK;
}

int bk4819_dcs_rx_polarity(bk4819_t *ctx, uint8_t *pol) {
    uint16_t v;
    if (pol == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0C, &v));
    *pol = (uint8_t)((v >> 14) & 3u);
    return BK48XX_OK;
}

/* ------------------------------------------------------------------------------------------ */
/* Interrupts and GPIO                                                                         */
/* ------------------------------------------------------------------------------------------ */

int bk4819_irq_set_mask(bk4819_t *ctx, uint16_t mask) {
    return wr(ctx, BK4819_REG_3F, mask);
}

uint16_t bk4819_irq_rx_mask(bool ctcss, bool dcs, bool vox, bool dtmf) {
    unsigned m = BK4819_IRQ_SQUELCH_FOUND | BK4819_IRQ_SQUELCH_LOST;
    if (ctcss) {
        m |= BK4819_IRQ_CXCSS_TAIL | BK4819_IRQ_CTCSS_FOUND | BK4819_IRQ_CTCSS_LOST;
    }
    if (dcs) {
        m |= BK4819_IRQ_CXCSS_TAIL | BK4819_IRQ_CDCSS_FOUND | BK4819_IRQ_CDCSS_LOST;
    }
    if (vox) {
        m |= BK4819_IRQ_VOX_FOUND | BK4819_IRQ_VOX_LOST;
    }
    if (dtmf) {
        m |= BK4819_IRQ_DTMF_5TONE;
    }
    return U16(m);
}

int bk4819_irq_pending(bk4819_t *ctx, bool *pending) {
    uint16_t v;
    if (pending == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0C, &v));
    *pending = (v & BK4819_REG_0C_INT_REQUEST_MASK) != 0u;
    return BK48XX_OK;
}

int bk4819_irq_read(bk4819_t *ctx, uint16_t *flags) {
    if (flags == NULL) {
        return BK48XX_EINVAL;
    }
    return bk4819_read_reg(ctx, BK4819_REG_02, flags);
}

int bk4819_irq_clear(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_02, 0x0000u);
}

int bk4819_irq_service(bk4819_t *ctx, uint16_t *flags) {
    bool pending;
    if (flags == NULL) {
        return BK48XX_EINVAL;
    }
    *flags = 0;
    TRY(bk4819_irq_pending(ctx, &pending));
    if (!pending) {
        return BK48XX_OK;
    }
    TRY(bk4819_irq_clear(ctx)); /* vendor: clear the request before reading the flags */
    return bk4819_irq_read(ctx, flags);
}

int bk4819_gpio_set_output(bk4819_t *ctx, uint8_t bit, bool level) {
    uint16_t v;
    if (bit > 6u) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_33, &v));
    v = U16(v & ~(0x0101u << bit));
    if (level) {
        v = U16(v | (1u << bit));
    }
    return wr(ctx, BK4819_REG_33, v);
}

int bk4819_gpio_set_input(bk4819_t *ctx, uint8_t bit) {
    if (bit > 6u) {
        return BK48XX_EINVAL;
    }
    return bk4819_modify_reg(ctx, BK4819_REG_33, U16(0x0100u << bit), U16(0x0100u << bit));
}

int bk4819_gpio_set_function(bk4819_t *ctx, uint8_t bit, uint8_t type) {
    unsigned shift;
    if (bit > 6u || type > 15u) {
        return BK48XX_EINVAL;
    }
    shift = 4u * (bit < 4u ? bit : bit - 4u);
    return bk4819_modify_reg(ctx, bit < 4u ? BK4819_REG_34 : BK4819_REG_35, U16(0xFu << shift),
                             U16((unsigned)type << shift));
}

int bk4819_gpio_read_inputs(bk4819_t *ctx, uint8_t *levels) {
    uint16_t v;
    if (levels == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0A, &v));
    *levels = (uint8_t)(v & 0x7Fu);
    return BK48XX_OK;
}

/* ------------------------------------------------------------------------------------------ */
/* DTMF                                                                                        */
/* ------------------------------------------------------------------------------------------ */

/* Symbol matrix indexed row * 4 + column. */
static const char dtmf_matrix[16] = {'1', '2', '3', 'A', '4', '5', '6', 'B',
                                     '7', '8', '9', 'C', '*', '0', '#', 'D'};
static const uint16_t dtmf_row[4] = {0x1C1C, 0x1F0E, 0x225C, 0x25F3}; /* 697 770 852 941 Hz */
static const uint16_t dtmf_col[4] = {0x30C2, 0x35E1, 0x3B91, 0x41DC}; /* 1209 1336 1477 1633 Hz */

bool bk4819_dtmf_tone_words(char symbol, uint16_t *row, uint16_t *col) {
    unsigned i;
    for (i = 0; i < 16u; i++) {
        if (dtmf_matrix[i] == symbol) {
            if (row != NULL) {
                *row = dtmf_row[i / 4u];
            }
            if (col != NULL) {
                *col = dtmf_col[i % 4u];
            }
            return true;
        }
    }
    return false;
}

char bk4819_dtmf_code_to_char(uint8_t code) {
    static const char map[16] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                 '8', '9', 'A', 'B', 'C', 'D', '*', '#'};
    return map[code & 0x0Fu];
}

int bk4819_dtmf_set_symbol(bk4819_t *ctx, char symbol) {
    uint16_t r, c;
    if (!bk4819_dtmf_tone_words(symbol, &r, &c)) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_71, r));
    return wr(ctx, BK4819_REG_72, c);
}

int bk4819_dtmf_rx_enable(bk4819_t *ctx, uint8_t threshold, uint8_t max_symbols) {
    /* REG_24: bit 15 and bit 6 (undocumented, always 1), threshold <14:7>, enable, DTMF mode */
    if (max_symbols > 15u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_21, 0x06D8u));
    return wr(
        ctx, BK4819_REG_24,
        U16(0x8000u | ((unsigned)threshold << 7) | 0x0040u | 0x0020u | 0x0010u | max_symbols));
}

int bk4819_dtmf_rx_disable(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_24, 0x0000u);
}

int bk4819_dtmf_rx_symbol(bk4819_t *ctx, char *symbol) {
    uint16_t v;
    if (symbol == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0B, &v));
    *symbol = bk4819_dtmf_code_to_char(
        (uint8_t)((v & BK4819_REG_0B_DTMF_5TONE_CODE_MASK) >> BK4819_REG_0B_DTMF_5TONE_CODE_SHIFT));
    return BK48XX_OK;
}

int bk4819_dtmf_play_digit(bk4819_t *ctx, char symbol, bool loopback, uint8_t gain) {
    if (gain > 127u || !bk4819_dtmf_tone_words(symbol, NULL, NULL)) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_21, 0x06D8u));
    TRY(wr(ctx, BK4819_REG_24, 0x8C7Eu)); /* decoder on, so the radio decodes its own tones */
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(bk4819_set_af_route(ctx, loopback ? BK4819_AF_BEEP_TX : BK4819_AF_MUTE));
    TRY(wr(ctx, BK4819_REG_70, U16(0x8080u | ((unsigned)gain << 8) | gain)));
    TRY(bk4819_enable_tx_link(ctx));
    delay_ms(ctx, 50);
    TRY(bk4819_dtmf_set_symbol(ctx, symbol));
    return bk4819_tx_audio_mute(ctx, false);
}

int bk4819_dtmf_tx_end(bk4819_t *ctx) {
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(bk4819_set_af_route(ctx, BK4819_AF_MUTE));
    TRY(wr(ctx, BK4819_REG_70, 0x0000u));
    TRY(bk4819_dtmf_rx_disable(ctx));
    TRY(bk4819_enable_tx_voice(ctx));
    return bk4819_tx_audio_mute(ctx, false);
}

/* ------------------------------------------------------------------------------------------ */
/* Tones, 5-tone                                                                               */
/* ------------------------------------------------------------------------------------------ */

int bk4819_tone1_set(bk4819_t *ctx, uint16_t word, uint8_t gain) {
    if (gain > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_70, U16(0x8000u | ((unsigned)gain << 8))));
    return wr(ctx, BK4819_REG_71, word);
}

int bk4819_tones_off(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_70, 0x0000u);
}

int bk4819_tx_single_tone(bk4819_t *ctx, uint16_t hz, uint8_t gain, bool loopback) {
    if (gain > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(bk4819_tone1_set(ctx, bk4819_tone_word_hz(hz), gain));
    TRY(bk4819_set_af_route(ctx, loopback ? BK4819_AF_BEEP_TX : BK4819_AF_MUTE));
    TRY(bk4819_enable_tx_link(ctx));
    delay_ms(ctx, 50);
    return bk4819_tx_audio_mute(ctx, false);
}

int bk4819_roger_beep(bk4819_t *ctx, uint16_t tone1_hz, uint16_t tone2_hz, uint16_t ms_each) {
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(bk4819_set_af_route(ctx, BK4819_AF_MUTE));
    TRY(wr(ctx, BK4819_REG_70, 0xE000u)); /* Tone1 on, gain 96 */
    TRY(bk4819_enable_tx_link(ctx));
    delay_ms(ctx, 50); /* lead-in with the generator muted */
    TRY(wr(ctx, BK4819_REG_71, bk4819_tone_word_hz(tone1_hz)));
    TRY(bk4819_tx_audio_mute(ctx, false));
    delay_ms(ctx, ms_each);
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(wr(ctx, BK4819_REG_71, bk4819_tone_word_hz(tone2_hz)));
    TRY(bk4819_tx_audio_mute(ctx, false));
    delay_ms(ctx, ms_each);
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(bk4819_tones_off(ctx));
    return bk4819_enable_tx_voice(ctx);
}

int bk4819_beep_local_start(bk4819_t *ctx, uint16_t hz, uint8_t gain) {
    if (gain > 127u) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_set_af_route(ctx, BK4819_AF_BEEP_TX));
    TRY(wr(ctx, BK4819_REG_70, U16(0x8000u | ((unsigned)gain << 8))));
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_LOCAL_TONE));
    TRY(wr(ctx, BK4819_REG_71, bk4819_tone_word_hz(hz)));
    return bk4819_tx_audio_mute(ctx, false);
}

int bk4819_beep_local_stop(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    TRY(bk4819_set_af_route(ctx, BK4819_AF_FM));
    return bk4819_tones_off(ctx);
}

/* Vendor 5-tone plan (141 Hz spacing), symbols 0..9, A..D, E. */
static const uint16_t five_tone_words[15] = {6195,  7650,  9106,  10562, 12018, 13473, 14929, 16385,
                                             17841, 19296, 22208, 25140, 20752, 23695, 5111};

uint16_t bk4819_five_tone_word(uint8_t symbol) {
    return symbol < ARRAY_LEN(five_tone_words) ? five_tone_words[symbol] : 0u;
}

int bk4819_five_tone_tx(bk4819_t *ctx, const uint8_t *symbols, size_t n, uint16_t tone_ms) {
    size_t i;
    if (symbols == NULL) {
        return BK48XX_EINVAL;
    }
    for (i = 0; i < n; i++) {
        if (symbols[i] > 14u) {
            return BK48XX_EINVAL;
        }
    }
    TRY(bk4819_set_af_route(ctx, BK4819_AF_BEEP_TX));
    TRY(wr(ctx, BK4819_REG_70, 0xE000u));
    TRY(bk4819_tx_audio_mute(ctx, true));
    TRY(wr(ctx, BK4819_REG_37, BK4819_POWER_TX));
    TRY(wr(ctx, BK4819_REG_52, 0x028Fu));
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    TRY(bk4819_enable_tx_link(ctx));
    delay_ms(ctx, 50);
    for (i = 0; i < n; i++) {
        TRY(wr(ctx, BK4819_REG_71, five_tone_words[symbols[i]]));
        TRY(bk4819_tx_audio_mute(ctx, false));
        delay_ms(ctx, tone_ms);
    }
    TRY(bk4819_tx_audio_mute(ctx, true));
    delay_ms(ctx, 50);
    TRY(wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE));
    TRY(bk4819_set_af_route(ctx, BK4819_AF_FM));
    TRY(bk4819_tx_audio_mute(ctx, false));
    return bk4819_tones_off(ctx);
}

int bk4819_five_tone_rx_enable(bk4819_t *ctx, uint8_t threshold) {
    static const uint8_t coeff[15] = {0x74, 0x6E, 0x66, 0x5C, 0x53, 0x49, 0x3E, 0x30,
                                      0x24, 0x18, 0xFB, 0xE2, 0x0B, 0xEF, 0x77};
    unsigned n;
    for (n = 0; n < 15u; n++) {
        TRY(wr(ctx, BK4819_REG_09, U16((n << 12) | coeff[n])));
    }
    TRY(wr(ctx, BK4819_REG_21, 0x06FDu));
    return wr(ctx, BK4819_REG_24, U16(0x802Eu | ((unsigned)threshold << 7)));
}

/* ------------------------------------------------------------------------------------------ */
/* Scrambler, VOX                                                                              */
/* ------------------------------------------------------------------------------------------ */

uint16_t bk4819_scrambler_word_step(uint8_t step) {
    return U16(0x68DCu + (unsigned)step * 0x408u);
}

uint16_t bk4819_scrambler_word_hz(uint16_t hz) {
    return bk4819_tone_word_hz(hz);
}

int bk4819_scrambler_enable_word(bk4819_t *ctx, uint16_t word) {
    TRY(set_bits(ctx, BK4819_REG_31, BK4819_REG_31_SCRAMBLE_EN_MASK, true));
    return wr(ctx, BK4819_REG_71, word);
}

int bk4819_scrambler_enable_step(bk4819_t *ctx, uint8_t step) {
    if (step > 9u) {
        return BK48XX_EINVAL;
    }
    return bk4819_scrambler_enable_word(ctx, bk4819_scrambler_word_step(step));
}

int bk4819_scrambler_enable_hz(bk4819_t *ctx, uint16_t hz) {
    if (hz < 2600u || hz > 3500u) { /* vendor inversion range */
        return BK48XX_EINVAL;
    }
    return bk4819_scrambler_enable_word(ctx, bk4819_scrambler_word_hz(hz));
}

int bk4819_scrambler_disable(bk4819_t *ctx) {
    return set_bits(ctx, BK4819_REG_31, BK4819_REG_31_SCRAMBLE_EN_MASK, false);
}

int bk4819_vox_enable(bk4819_t *ctx, uint16_t on_threshold, uint16_t off_threshold) {
    if (on_threshold > 0x7FFu || off_threshold > 0x7FFu) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_46, U16(0xA000u | on_threshold)));
    TRY(wr(ctx, BK4819_REG_79, U16(0x1800u | off_threshold)));
    TRY(wr(ctx, BK4819_REG_7A, 0x289Au));
    return set_bits(ctx, BK4819_REG_31, BK4819_REG_31_VOX_EN_MASK, true);
}

int bk4819_vox_disable(bk4819_t *ctx) {
    return set_bits(ctx, BK4819_REG_31, BK4819_REG_31_VOX_EN_MASK, false);
}

int bk4819_vox_set_delay_ms(bk4819_t *ctx, uint16_t ms) {
    unsigned f = ms / 128u;
    if (f > 15u) {
        f = 15u;
    }
    return bk4819_modify_reg(ctx, BK4819_REG_7A, BK4819_REG_7A_VOX_OFF_DELAY_MASK,
                             U16(f << BK4819_REG_7A_VOX_OFF_DELAY_SHIFT));
}

int bk4819_vox_active(bk4819_t *ctx, bool *active) {
    uint16_t v;
    if (active == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0C, &v));
    *active = (v & BK4819_REG_0C_VOX_MASK) != 0u;
    return BK48XX_OK;
}

/* ------------------------------------------------------------------------------------------ */
/* FSK                                                                                         */
/* ------------------------------------------------------------------------------------------ */

#define FSK_IDLE 0x0068u /* preamble 7 bytes, sync 4 bytes, nothing enabled */

int bk4819_fsk_configure(bk4819_t *ctx, uint16_t baud, uint16_t bytes, bool crc) {
    unsigned len;
    if (bytes < 1u || bytes > 2048u || baud == 0u) {
        return BK48XX_EINVAL;
    }
    len = (unsigned)bytes - 1u; /* N - 1 convention (C030) */
    TRY(wr(ctx, BK4819_REG_70, 0x00E0u));
    TRY(wr(ctx, BK4819_REG_72, bk4819_tone_word_hz(baud)));
    TRY(wr(ctx, BK4819_REG_58, 0x00C1u));
    TRY(wr(ctx, BK4819_REG_5C, crc ? 0x5665u : 0x5625u));
    /* REG_5D: <15:8> length low byte, <7:5> high 3 bits */
    return wr(ctx, BK4819_REG_5D, U16(((len & 0xFFu) << 8) | (((len >> 8) & 7u) << 5)));
}

int bk4819_fsk_reset(bk4819_t *ctx, uint16_t delay_ms_val) {
    TRY(wr(ctx, BK4819_REG_3F, 0x0000u));
    TRY(wr(ctx, BK4819_REG_59, FSK_IDLE));
    delay_ms(ctx, delay_ms_val);
    return wr(ctx, BK4819_REG_30, BK4819_MODE_IDLE);
}

int bk4819_fsk_stop(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_70, 0x0000u));
    return wr(ctx, BK4819_REG_58, 0x0000u);
}

int bk4819_fsk_set_sync(bk4819_t *ctx, uint8_t b0, uint8_t b1, uint8_t b2, uint8_t b3) {
    TRY(wr(ctx, BK4819_REG_5A, U16(((unsigned)b0 << 8) | b1)));
    return wr(ctx, BK4819_REG_5B, U16(((unsigned)b2 << 8) | b3));
}

int bk4819_fsk_set_framing(bk4819_t *ctx, uint8_t preamble_bytes, uint8_t sync_bytes) {
    if (preamble_bytes < 1u || preamble_bytes > 16u || (sync_bytes != 2u && sync_bytes != 4u)) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_59,
              U16(((unsigned)(preamble_bytes - 1u) << 4) | (sync_bytes == 4u ? 0x0008u : 0u)));
}

int bk4819_fsk_set_fifo_thresholds(bk4819_t *ctx, uint8_t tx_almost_empty, uint8_t rx_almost_full) {
    if (tx_almost_empty > 127u || rx_almost_full > 7u) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_5E, U16(((unsigned)tx_almost_empty << 3) | rx_almost_full));
}

int bk4819_fsk_clear_tx_fifo(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_59, U16(FSK_IDLE | 0x8000u))); /* write 1, then 0 */
    return wr(ctx, BK4819_REG_59, FSK_IDLE);
}

int bk4819_fsk_clear_rx_fifo(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_59, U16(FSK_IDLE | 0x4000u));
}

int bk4819_fsk_fifo_write(bk4819_t *ctx, const uint16_t *words, size_t n) {
    size_t i;
    if (words == NULL && n != 0u) {
        return BK48XX_EINVAL;
    }
    for (i = 0; i < n; i++) {
        TRY(wr(ctx, BK4819_REG_5F, words[i]));
    }
    return BK48XX_OK;
}

int bk4819_fsk_fifo_read(bk4819_t *ctx, uint16_t *words, size_t n) {
    size_t i;
    if (words == NULL && n != 0u) {
        return BK48XX_EINVAL;
    }
    for (i = 0; i < n; i++) {
        TRY(bk4819_read_reg(ctx, BK4819_REG_5F, &words[i]));
    }
    return BK48XX_OK;
}

int bk4819_fsk_tx_packet(bk4819_t *ctx, const uint16_t *words, size_t n, bool scramble) {
    unsigned poll;
    bool done = false;
    delay_ms(ctx, 20);
    TRY(wr(ctx, BK4819_REG_3F, BK4819_IRQ_FSK_TX_FINISHED));
    TRY(bk4819_fsk_clear_tx_fifo(ctx));
    TRY(bk4819_fsk_fifo_write(ctx, words, n));
    delay_ms(ctx, 20);
    TRY(wr(ctx, BK4819_REG_59, scramble ? 0x2868u : 0x0868u));
    for (poll = 0; poll < 200u; poll++) {
        uint16_t st;
        TRY(bk4819_read_reg(ctx, BK4819_REG_0C, &st));
        if ((st & BK4819_REG_0C_INT_REQUEST_MASK) != 0u) {
            done = true;
            break;
        }
        delay_ms(ctx, 5);
    }
    TRY(bk4819_irq_clear(ctx));
    delay_ms(ctx, 20);
    TRY(bk4819_fsk_reset(ctx, 30));
    return done ? BK48XX_OK : BK48XX_ETIMEOUT;
}

int bk4819_fsk_rx_start(bk4819_t *ctx, bool scramble) {
    TRY(bk4819_fsk_reset(ctx, 30));
    TRY(bk4819_irq_clear(ctx));
    TRY(wr(ctx, BK4819_REG_3F, 0x0000u));
    TRY(bk4819_rx_on(ctx));
    TRY(wr(ctx, BK4819_REG_3F, U16(BK4819_IRQ_FSK_RX_FINISHED | BK4819_IRQ_FSK_FIFO_ALMOST_FULL)));
    TRY(bk4819_fsk_clear_rx_fifo(ctx));
    return wr(ctx, BK4819_REG_59, scramble ? 0x3068u : 0x1068u);
}

int bk4819_fsk_rx_service(bk4819_t *ctx, uint8_t almost_full_words, uint8_t finish_words,
                          uint16_t *out, size_t max, size_t *n, uint16_t *flags) {
    unsigned guard;
    if (out == NULL || n == NULL || flags == NULL) {
        return BK48XX_EINVAL;
    }
    *n = 0;
    *flags = 0;
    for (guard = 0; guard < 256u; guard++) {
        uint16_t st, f;
        unsigned want = 0;
        TRY(bk4819_read_reg(ctx, BK4819_REG_0C, &st));
        if ((st & BK4819_REG_0C_INT_REQUEST_MASK) == 0u) {
            break;
        }
        TRY(bk4819_irq_clear(ctx));
        TRY(bk4819_irq_read(ctx, &f));
        *flags = U16(*flags | f);
        if ((f & BK4819_IRQ_FSK_FIFO_ALMOST_FULL) != 0u) {
            want += almost_full_words;
        }
        if ((f & BK4819_IRQ_FSK_RX_FINISHED) != 0u) {
            want += finish_words;
        }
        while (want-- != 0u && *n < max) {
            TRY(bk4819_read_reg(ctx, BK4819_REG_5F, &out[*n]));
            (*n)++;
        }
    }
    return BK48XX_OK;
}

bool bk4819_fsk_crc_ok(uint16_t reg0b, bool vendor_polarity) {
    bool bit = (reg0b & BK4819_REG_0B_FSK_RX_CRC_OK_MASK) != 0u;
    return vendor_polarity ? bit : !bit;
}

int bk4819_fsk_roger_burst(bk4819_t *ctx, uint16_t wait_ms) {
    static const uint16_t words[7] = {0xF1A2, 0x7446, 0x61A4, 0x6544, 0x4E8A, 0xE044, 0xEA84};
    TRY(bk4819_set_af_route(ctx, BK4819_AF_MUTE));
    TRY(wr(ctx, BK4819_REG_58, 0x37C3u)); /* FFSK 1200/1800 TX, RX mode 5, gain 3, RX BW 1 (C029) */
    TRY(wr(ctx, BK4819_REG_72, bk4819_tone_word_hz(1200)));
    TRY(wr(ctx, BK4819_REG_70, 0x00E0u));
    TRY(wr(ctx, BK4819_REG_5D, 0x0D00u)); /* 14 bytes - 1 */
    TRY(bk4819_fsk_clear_tx_fifo(ctx));
    TRY(bk4819_fsk_set_sync(ctx, 0x55, 0x55, 0x55, 0xAA));
    TRY(wr(ctx, BK4819_REG_5C, 0xAA30u)); /* CRC off */
    TRY(bk4819_fsk_fifo_write(ctx, words, 7));
    delay_ms(ctx, 20);
    TRY(wr(ctx, BK4819_REG_59, 0x0868u)); /* TX enable, no scrambler */
    delay_ms(ctx, wait_ms);
    TRY(wr(ctx, BK4819_REG_59, FSK_IDLE));
    TRY(bk4819_tones_off(ctx));
    return wr(ctx, BK4819_REG_58, 0x0000u);
}

int bk4819_mdc1200_rx_setup(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_70, 0x00E0u));
    TRY(wr(ctx, BK4819_REG_72, bk4819_tone_word_hz(1200)));
    TRY(wr(ctx, BK4819_REG_58, 0x3F03u));                  /* FFSK 1200/1800 TX and RX, gain 3 */
    TRY(bk4819_fsk_set_sync(ctx, 0x72, 0x40, 0x99, 0xA7)); /* bit-XORed MDC1200 sync */
    TRY(wr(ctx, BK4819_REG_5C, 0x5625u));                  /* CRC off */
    TRY(wr(ctx, BK4819_REG_5E, 0x0201u));
    TRY(wr(ctx, BK4819_REG_5D, 0x3600u));
    TRY(wr(ctx, BK4819_REG_59, 0xC008u));
    TRY(wr(ctx, BK4819_REG_59, 0x1008u));
    return bk4819_irq_clear(ctx);
}

int bk4819_mdc1200_tx_setup(bk4819_t *ctx, uint16_t bytes) {
    if (bytes < 1u || bytes > 2048u) {
        return BK48XX_EINVAL;
    }
    TRY(wr(ctx, BK4819_REG_70, 0x00E0u));
    TRY(wr(ctx, BK4819_REG_72, bk4819_tone_word_hz(1200)));
    TRY(wr(ctx, BK4819_REG_58, 0x3C03u));
    TRY(bk4819_fsk_set_sync(ctx, 0, 0, 0, 0));
    TRY(wr(ctx, BK4819_REG_5C, 0x5625u));
    TRY(wr(ctx, BK4819_REG_5D,
           U16(((unsigned)(bytes - 1u) & 0xFFu) << 8 | (((unsigned)(bytes - 1u) >> 8) & 7u) << 5)));
    TRY(wr(ctx, BK4819_REG_2B, 0x0005u)); /* TX HPF300 and pre-emphasis off */
    return bk4819_subtone_disable(ctx);
}

int bk4819_aprs_rx_setup(bk4819_t *ctx) {
    TRY(wr(ctx, BK4819_REG_3F, 0x0000u));
    TRY(wr(ctx, BK4819_REG_58, 0x33C3u));
    TRY(wr(ctx, BK4819_REG_72, bk4819_tone_word_hz(1200)));
    TRY(bk4819_fsk_set_sync(ctx, 0xFE, 0xFE, 0xFE, 0xFE));
    TRY(wr(ctx, BK4819_REG_5C, 0xAA30u));
    TRY(wr(ctx, BK4819_REG_5D, 0xFF00u));
    TRY(wr(ctx, BK4819_REG_59, 0x4068u));
    TRY(wr(ctx, BK4819_REG_59, 0x1068u));
    return wr(
        ctx, BK4819_REG_3F,
        U16(BK4819_IRQ_FSK_RX_SYNC | BK4819_IRQ_FSK_FIFO_ALMOST_FULL | BK4819_IRQ_FSK_RX_FINISHED));
}

/* ------------------------------------------------------------------------------------------ */
/* Frequency counter and sweep                                                                 */
/* ------------------------------------------------------------------------------------------ */

int bk4819_freqcount_start(bk4819_t *ctx, uint8_t time) {
    if (time > 3u) {
        return BK48XX_EINVAL;
    }
    return wr(ctx, BK4819_REG_32, U16(0x0245u | ((unsigned)time << 14)));
}

int bk4819_freqcount_stop(bk4819_t *ctx) {
    return wr(ctx, BK4819_REG_32, 0x0244u);
}

int bk4819_freqcount_read(bk4819_t *ctx, bool *busy, uint32_t *word) {
    uint16_t hi, lo;
    if (busy == NULL || word == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_0D, &hi));
    *busy = (hi & BK4819_REG_0D_SCAN_BUSY_MASK) != 0u;
    if (!*busy) {
        TRY(bk4819_read_reg(ctx, BK4819_REG_0E, &lo));
        *word = ((uint32_t)(hi & BK4819_REG_0D_FREQ_HI_MASK) << 16) | lo;
    }
    return BK48XX_OK;
}

/* NOVEL: composition of the documented retune, settle and read pieces. */
int bk4819_rssi_sweep(bk4819_t *ctx, const bk4819_sweep_cfg_t *cfg, uint16_t *out) {
    uint16_t mode, i, dummy;
    if (cfg == NULL || out == NULL) {
        return BK48XX_EINVAL;
    }
    TRY(bk4819_read_reg(ctx, BK4819_REG_30, &mode));
    for (i = 0; i < cfg->count; i++) {
        TRY(bk4819_set_frequency_word(ctx, cfg->start_word + (uint32_t)i * cfg->step_word));
        TRY(wr(ctx, BK4819_REG_30, 0x0000u)); /* retrigger the VCO calibration */
        TRY(wr(ctx, BK4819_REG_30, mode));
        bk48xx_delay_us(ctx->hal, cfg->settle_us);
        if (cfg->wait_glitch) {
            (void)bk4819_wait_settled(ctx, 8); /* a timeout still yields a reading */
        }
        if (cfg->discard_first) {
            TRY(bk4819_read_rssi(ctx, &dummy));
        }
        TRY(bk4819_read_rssi(ctx, &out[i]));
    }
    return BK48XX_OK;
}
