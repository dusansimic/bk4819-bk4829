/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

/**
 * @file bk4819.h
 * Clean-room reference driver for the Beken BK4819 (see docs/bk4819/ in this repository).
 *
 * Conventions: every function taking a context returns BK48XX_OK (0) or a negative BK48XX_E*
 * code. Pure computations take no context and never touch the bus (unit-testable). Doc
 * comments end with "KB:" (knowledge-base pages) and "Confidence:" (DS, MULTI, SINGLE,
 * INFER, NOVEL) and, where the KB has a conflict, "Conflict: Cxxx" (docs/conflicts.md).
 * Frequencies: hz = Hz, dhz = 0.1 Hz, "word" = 10 Hz units. Sleep/delay times use the HAL.
 * Board-level GPIO (PA enable, LNA path, LEDs) is not handled here except through
 * bk4819_gpio_*.
 */
#ifndef BK4819_H
#define BK4819_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bk4819_regs.h"
#include "bk48xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------------------------------ */
/* Constants                                                                                   */
/* ------------------------------------------------------------------------------------------ */

#define BK4819_CHIP_ID 0x4819u

/** REG_30 mode words (docs/bk4819/sequences/rx.md). */
#define BK4819_MODE_IDLE 0x0000u
#define BK4819_MODE_RX 0xBFF1u          /**< FM receive */
#define BK4819_MODE_RX_NO_AF 0xBDF1u    /**< receive, AF DAC off (SINGLE) */
#define BK4819_MODE_AF_DAC_ONLY 0x0200u /**< retrigger / pre-write word */
#define BK4819_MODE_TX_VOICE 0xC1FEu    /**< voice TX (mic ADC on) */
#define BK4819_MODE_TX_TONE 0xC3FAu     /**< tone / DTMF TX (AF DAC on, mic ADC off) */
#define BK4819_MODE_LOCAL_TONE 0x0302u  /**< local tone, no RF */

/** REG_37 power words. */
#define BK4819_POWER_TX 0x1D0Fu    /**< init and TX, RF LDO 2.4 V */
#define BK4819_POWER_RX 0x1F0Fu    /**< RX, RF LDO 2.7 V */
#define BK4819_POWER_SLEEP 0x1D00u /**< blocks off */

/** REG_47 AF output routes (route << 8 | 0x6040). */
typedef enum bk4819_af_route {
    BK4819_AF_MUTE = 0,
    BK4819_AF_FM = 1,
    BK4819_AF_TONE_RX = 2,
    BK4819_AF_BEEP_TX = 3,
    BK4819_AF_RAW = 4,
    BK4819_AF_USB = 5,
    BK4819_AF_CTCSS_TEST = 6,
    BK4819_AF_AM = 7,
    BK4819_AF_FSK_TEST = 8,
    BK4819_AF_BYPASS = 9
} bk4819_af_route_t;

typedef enum bk4819_modulation {
    BK4819_MOD_FM,
    BK4819_MOD_AM,
    BK4819_MOD_USB,
    BK4819_MOD_BYP,
    BK4819_MOD_RAW
} bk4819_modulation_t;

typedef enum bk4819_bandwidth { BK4819_BW_WIDE, BK4819_BW_NARROW } bk4819_bandwidth_t;

/** Crystal family: constants for tone/CTCSS words differ (docs: frequency-synthesis). */
typedef enum bk4819_xtal_family {
    BK4819_XTAL_FAMILY_26 = 0, /**< 13 / 26 MHz (default) */
    BK4819_XTAL_FAMILY_OTHER   /**< 12.8 / 19.2 / 25.6 / 38.4 MHz */
} bk4819_xtal_family_t;

/** Interrupt bits (same positions in REG_02 flags and REG_3F enables). */
#define BK4819_IRQ_FSK_TX_FINISHED BK4819_REG_02_FSK_TX_FINISHED_MASK
#define BK4819_IRQ_FSK_FIFO_ALMOST_EMPTY BK4819_REG_02_FSK_FIFO_ALMOST_EMPTY_MASK
#define BK4819_IRQ_FSK_RX_FINISHED BK4819_REG_02_FSK_RX_FINISHED_MASK
#define BK4819_IRQ_FSK_FIFO_ALMOST_FULL BK4819_REG_02_FSK_FIFO_ALMOST_FULL_MASK
#define BK4819_IRQ_DTMF_5TONE BK4819_REG_02_DTMF_5TONE_FOUND_MASK
#define BK4819_IRQ_CXCSS_TAIL BK4819_REG_02_CXCSS_TAIL_FOUND_MASK
#define BK4819_IRQ_CDCSS_FOUND BK4819_REG_02_CDCSS_FOUND_MASK
#define BK4819_IRQ_CDCSS_LOST BK4819_REG_02_CDCSS_LOST_MASK
#define BK4819_IRQ_CTCSS_FOUND BK4819_REG_02_CTCSS_FOUND_MASK
#define BK4819_IRQ_CTCSS_LOST BK4819_REG_02_CTCSS_LOST_MASK
#define BK4819_IRQ_VOX_FOUND BK4819_REG_02_VOX_FOUND_MASK
#define BK4819_IRQ_VOX_LOST BK4819_REG_02_VOX_LOST_MASK
#define BK4819_IRQ_SQUELCH_FOUND BK4819_REG_02_SQUELCH_FOUND_MASK
#define BK4819_IRQ_SQUELCH_LOST BK4819_REG_02_SQUELCH_LOST_MASK
#define BK4819_IRQ_FSK_RX_SYNC BK4819_REG_02_FSK_RX_SYNC_MASK

/** Context. Driver-owned state only. Zero-initialise, then call bk4819_ctx_init(). */
typedef struct bk4819 {
    const bk48xx_hal_t *hal;
    bk4819_xtal_family_t xtal_family; /**< selects tone / CTCSS constants */
} bk4819_t;

/** Squelch thresholds (units: REG_78 half-dB steps, REG_4F noise, REG_4D/4E glitch). */
typedef struct bk4819_squelch_cfg {
    uint8_t open_rssi, close_rssi;
    uint8_t open_noise, close_noise; /**< 0..127 */
    uint8_t open_glitch, close_glitch;
} bk4819_squelch_cfg_t;

/** Init options; bk4819_init_cfg_default() gives the K5-stock-derived values. */
typedef struct bk4819_init_cfg {
    uint16_t pll_trim;       /**< REG_1F (0x5454; 0xA656 is the documented alternative) */
    uint16_t band_threshold; /**< REG_3E (0xA037) */
    uint16_t gpio_state;     /**< REG_33 initial value (0x9000, board parameter) */
    uint16_t mic_sens_word;  /**< REG_7D (0xE940 | level) */
    uint16_t af_gain_word;   /**< REG_48 (0xB3A8) */
    bool mic_agc;            /**< write REG_19 = 0x1041 (MIC AGC on); false leaves reset */
} bk4819_init_cfg_t;

typedef enum bk4819_init_profile {
    BK4819_INIT_K5,     /**< bk4819_init() (34 writes) */
    BK4819_INIT_BEKEN,  /**< vendor reference RF_Initial */
    BK4819_INIT_NICFW,  /**< nicFW (RT-890) data table */
    BK4819_INIT_RT470X, /**< RT-470X stock disassembly */
} bk4819_init_profile_t;

/* ------------------------------------------------------------------------------------------ */
/* Context and raw register access                                                             */
/* ------------------------------------------------------------------------------------------ */

/** Bind a HAL to a context (no bus access). KB: docs/common/serial-bus.md. Confidence: DS. */
int bk4819_ctx_init(bk4819_t *ctx, const bk48xx_hal_t *hal);

/** Read a register. KB: docs/common/serial-bus.md. Confidence: MULTI. */
int bk4819_read_reg(bk4819_t *ctx, uint8_t reg, uint16_t *val);
/** Write a register. KB: docs/common/serial-bus.md. Confidence: MULTI. */
int bk4819_write_reg(bk4819_t *ctx, uint8_t reg, uint16_t val);
/** Read-modify-write: reg = (reg & ~mask) | (val & mask). Always writes back.
 * KB: docs/bk4819/sequences (all read-modify-write recipes). Confidence: MULTI. */
int bk4819_modify_reg(bk4819_t *ctx, uint8_t reg, uint16_t mask, uint16_t val);

/* ------------------------------------------------------------------------------------------ */
/* Reset, init, power states                                                                   */
/* ------------------------------------------------------------------------------------------ */

/** Soft reset: REG_00 = 0x8000 then 0x0000 (golden op "reset").
 * KB: common/power-and-reset.md (Reset). Confidence: MULTI. */
int bk4819_reset(bk4819_t *ctx);

/** Chip presence check: REG_00 == 0x4819 (golden op "probe_id"); *ok = result.
 * KB: bk4819/sequences/set-frequency.md. Confidence: SINGLE (default value is DS). */
int bk4819_probe_id(bk4819_t *ctx, bool *ok);

/** Default init options (K5 values). KB: sequences/init.md. Confidence: MULTI (values). */
bk4819_init_cfg_t bk4819_init_cfg_default(void);

/**
 * Power-on init with options: reset pair, REG_37 = 0x1D0F, REG_36 = 0x0022, AGC tables, MIC AGC
 * (optional), MIC sensitivity, AF gain, 16 DTMF coefficients, REG_1F, REG_3E, REG_33, REG_3F = 0.
 * Why this one: it is the only sequence that is MULTI-corroborated across lineages (K5 stock
 * decompile, Kezii, egzumer) and touches no undocumented register except REG_1F/REG_3E which
 * the KB lists as required board values; the other lists (RT-890 family) add many
 * undocumented words.
 * KB: bk4819/sequences/init.md (Canonical stock-style init). Confidence: SINGLE/MULTI.
 * Conflict: C005 (REG_3E), C012 (REG_33), C019 (REG_19 default is chip reset; cfg.mic_agc),
 * C052 (REG_1F).
 */
int bk4819_init_ex(bk4819_t *ctx, const bk4819_init_cfg_t *cfg);
/** bk4819_init_ex() with bk4819_init_cfg_default() (golden "init_dualtachyon_stock"). KB:
 * docs/bk4819/sequences/init.md. Confidence: SINGLE/MULTI. */
int bk4819_init(bk4819_t *ctx);
/** Alternative init lists from other lineages (golden vectors in init.md).
 * KB: bk4819/sequences/init.md (Variants by lineage). Confidence: SINGLE. */
int bk4819_init_profile(bk4819_t *ctx, bk4819_init_profile_t profile);

/** REG_30 = 0 (golden "idle"). KB: sequences/rx.md. Confidence: MULTI. */
int bk4819_idle(bk4819_t *ctx);
/** REG_30 = 0, REG_37 = 0x1D00 (golden "sleep"). KB: common/power-and-reset.md. Confidence: MULTI.
 */
int bk4819_sleep(bk4819_t *ctx);
/** REG_37 = 0x1D0F (golden "wake"); follow with rx_on or tx_on. KB: common/power-and-reset.md.
 * Confidence: MULTI. */
int bk4819_wake(bk4819_t *ctx);

/** Receive on: REG_37 = 0x1F0F, REG_30 = 0, REG_30 = 0xBFF1 (golden "rx_on"/"rx_turn_on").
 * KB: sequences/rx.md (Procedure: enter receive). Confidence: MULTI. */
int bk4819_rx_on(bk4819_t *ctx);
/** As rx_on but REG_30 = 0x0200 between (RT-890/OpenRTX variant; golden
 * "rx_turn_on_af_dac_first"). KB: sequences/rx.md. Confidence: MULTI. */
int bk4819_rx_on_af_dac_first(bk4819_t *ctx);
/** Transmit on (voice): REG_37 = 0x1D0F, REG_52 = 0x028F, REG_30 = 0, REG_30 = 0xC1FE
 * (golden "tx_on"). KB: sequences/set-frequency.md, tx.md. Confidence: MULTI. */
int bk4819_tx_on(bk4819_t *ctx);
/** RT-890 variant: ... REG_30 = 0x0200 then 0xC1FE (golden "tx_enable_mic"), 10 ms after REG_37
 * as in the stock driver is left to the caller. KB: sequences/tx.md. Confidence: SINGLE. */
int bk4819_tx_on_af_dac_first(bk4819_t *ctx);
/** Tone TX path: REG_30 = 0xC3FA (golden "enable_tx_link"). KB: sequences/tx.md. Confidence: MULTI.
 */
int bk4819_enable_tx_link(bk4819_t *ctx);
/** Voice TX path: REG_30 = 0xC1FE. KB: sequences/tx.md. Confidence: MULTI. */
int bk4819_enable_tx_voice(bk4819_t *ctx);
/**
 * K5 PrepareTransmit (golden "prepare_transmit"): REG_47 = 0x6040, REG_7E = 0x302E,
 * REG_50 = 0x3B20, then tx_on. KB: sequences/tx.md. Confidence: MULTI.
 */
int bk4819_prepare_transmit(bk4819_t *ctx);
/**
 * End tones / TX and resume receive (golden "turn_off_tones_turn_on_rx"): REG_70 = 0,
 * REG_47 = 0x6040, REG_50 = 0x3B20, REG_30 = 0, REG_30 = 0xBFF1 (REG_37 not rewritten).
 * KB: sequences/rx.md (leave receive). Confidence: SINGLE.
 */
int bk4819_turn_off_tones_turn_on_rx(bk4819_t *ctx);

/* ------------------------------------------------------------------------------------------ */
/* Frequency, band, crystal                                                                    */
/* ------------------------------------------------------------------------------------------ */

/** Hz to the 10 Hz frequency word (truncating; hz must be a multiple of 10).
 * KB: common/frequency-synthesis.md (Frequency word). Confidence: DS. */
static inline uint32_t bk4819_freq_to_word(uint32_t hz) {
    return hz / 10u;
}
/** Frequency word to Hz. KB: docs/common/frequency-synthesis.md. Confidence: DS. */
static inline uint32_t bk4819_word_to_freq(uint32_t word) {
    return word * 10u;
}
/** True when the word selects the UHF board path (>= 280 MHz = 28 000 000 words).
 * KB: common/frequency-synthesis.md (Front-end switching), tx-power.md. Confidence: MULTI. */
static inline bool bk4819_word_is_uhf(uint32_t word) {
    return word >= 28000000u;
}

/** Write the frequency word, REG_38 (low) then REG_39 (high) (golden "set_frequency").
 * KB: sequences/set-frequency.md. Confidence: DS. */
int bk4819_set_frequency_word(bk4819_t *ctx, uint32_t word);
/** set_frequency_word(hz / 10). Coverage limits are board policy (C002). Confidence: DS. KB:
 * docs/common/frequency-synthesis.md. */
int bk4819_set_frequency(bk4819_t *ctx, uint32_t hz);
/** Read the frequency word back from REG_38/REG_39. Confidence: DS. KB:
 * docs/common/frequency-synthesis.md. */
int bk4819_get_frequency_word(bk4819_t *ctx, uint32_t *word);
/** Frequency pair then rx_on (golden "tune_rx"). KB: sequences/set-frequency.md. Confidence: MULTI.
 */
int bk4819_tune_rx(bk4819_t *ctx, uint32_t hz);
/** Retune while receiving: frequency pair, read REG_30, REG_30 = 0, write it back (golden
 * "retune_vco_toggle"). KB: sequences/set-frequency.md. Confidence: SINGLE. */
int bk4819_retune_vco_toggle(bk4819_t *ctx, uint32_t hz);
/** Retune while receiving: frequency pair, read REG_30, write it with bit 15 cleared then the
 * original (golden "set_frequency_retrigger"). KB: sequences/rx.md. Confidence: SINGLE. */
int bk4819_set_frequency_retrigger(bk4819_t *ctx, uint32_t hz);

/** REG_3B value for a trim in 5 Hz steps: 22656 + trim. Pure.
 * KB: sequences/set-frequency.md (Crystal trim). Confidence: MULTI. */
static inline uint16_t bk4819_xtal_trim_word(int16_t trim) {
    return (uint16_t)(22656 + trim);
}
/** REG_3B = 22656 + trim; trim must be in -1000..+1000 (stock accepts only that range, else
 * EINVAL here). Golden "set_crystal_trim". Confidence: MULTI. KB:
 * docs/bk4819/sequences/set-frequency.md (Crystal trim). */
int bk4819_set_crystal_trim(bk4819_t *ctx, int16_t trim_steps);
/**
 * Select the crystal: 26, 25.6, 13, 12.8, 19.2 or 38.4 MHz (xtal_hz). Writes REG_3B, REG_3C
 * and, where the vendor routine does, REG_3D / REG_41; sets the context's xtal family.
 * Does NOT write REG_40 (the KB gives only conflicting deviation hints).
 * KB: bk4819/registers/REG_3C.md, common/frequency-synthesis.md. Confidence: SINGLE (not 26).
 * Conflict: C004 (38.4 MHz REG_3D follows 0x261C).
 */
int bk4819_set_crystal(bk4819_t *ctx, uint32_t xtal_hz);
/** VCO band threshold REG_3E raw write (default 0xA037). Conflict: C005. Confidence: MULTI. KB:
 * docs/bk4819/registers/REG_3E.md. */
int bk4819_set_band_threshold(bk4819_t *ctx, uint16_t threshold);
/** REG_3E word for a VCO ceiling: vco_hz / 96 / 640. Pure. KB: registers/REG_3E.md. Confidence: DS.
 */
static inline uint16_t bk4819_band_threshold_from_vco_hz(uint32_t vco_hz) {
    return (uint16_t)(vco_hz / 96u / 640u);
}

/* ------------------------------------------------------------------------------------------ */
/* Filters, modulation, AF route                                                               */
/* ------------------------------------------------------------------------------------------ */

/** Compose a REG_43 word. rf/weak: 0..7 (1.7..4.5 kHz, doubled when mode = 2), lpf2: 0..7,
 * bw_mode: 0 = 12.5k, 1 = 6.25k, 2 = 25k, demod_gain_6db: bit 2; bit 3 is always set (every
 * known word). Pure. KB: features/filters-bandwidth.md. Confidence: DS (fields), MULTI (bit 3). */
uint16_t bk4819_reg43_word(uint8_t rf, uint8_t weak, uint8_t lpf2, uint8_t bw_mode,
                           bool demod_gain_6db);
/** Write a whole REG_43 word. Confidence: MULTI. KB: docs/bk4819/features/filters-bandwidth.md. */
int bk4819_set_filter_word(bk4819_t *ctx, uint16_t reg43);
/** Wide = 0x3028, narrow = 0x4048 (golden "set_filter_bandwidth").
 * KB: sequences/filters.md. Confidence: MULTI. Conflict: C023 (TX LPF2 choice). */
int bk4819_set_filter_bandwidth(bk4819_t *ctx, bk4819_bandwidth_t bw);
/** Replace only the REG_43 bandwidth-mode field (bits 5:4; OpenRTX style). Confidence: SINGLE. KB:
 * docs/bk4819/features/filters-bandwidth.md. */
int bk4819_set_bandwidth_mode(bk4819_t *ctx, uint8_t bw_mode);
/** REG_43 word for a spectrum-sweep step (10 Hz units: 1, 10, 50, 100, 250, 500, 625, 833, 1000,
 * 1250, ...). Pure; steps above 1250 use 0x3628. KB: features/filters-bandwidth.md. Confidence:
 * SINGLE. */
uint16_t bk4819_reg43_for_step(uint16_t step_10hz);

/** REG_47 word for a route: 0x6040 | route << 8. Pure. KB: sequences/modulation.md. Confidence:
 * MULTI. */
static inline uint16_t bk4819_af_route_word(bk4819_af_route_t route) {
    return (uint16_t)(0x6040u | ((unsigned)route << 8));
}
/** Set the AF route (golden "set_af"). Mute = route 0. Conflict: C025 (raw numbers). KB:
 * docs/bk4819/sequences/modulation.md. Confidence: MULTI. */
int bk4819_set_af_route(bk4819_t *ctx, bk4819_af_route_t route);
/** Mute / unmute AF (route 0 / route 1). Confidence: MULTI. KB:
 * docs/bk4819/sequences/modulation.md. */
int bk4819_af_mute(bk4819_t *ctx, bool mute);
/** AF DAC enable via read-modify-write of REG_30 bit 9. KB: features/audio-rx.md. Confidence:
 * MULTI. */
int bk4819_set_af_dac(bk4819_t *ctx, bool enable);
/**
 * Select the receive demodulator (fagci/egzumer order; golden "set_modulation"): REG_47 route,
 * REG_48[3:0] = 0xF, REG_3D = 0 (USB) or 0x2AAB, REG_73 AFC-disable bit set unless FM.
 * Does not touch the AGC policy (use bk4819_agc_*). KB: sequences/modulation.md. Confidence:
 * SINGLE/MULTI (see page). Conflict: C025, C046 (AM REG_2B profile not applied).
 */
int bk4819_set_modulation(bk4819_t *ctx, bk4819_modulation_t mod);
/** TRM bypass entry: REG_47 |= 0x0903 and REG_7E &= 0xFFC7 (reads then writes both; golden
 * "enter_bypass"). KB: sequences/modulation.md. Confidence: DS. */
int bk4819_enter_bypass(bk4819_t *ctx);
/** Leave bypass: REG_47 = 0x6040, REG_7E = 0x302E (golden "exit_bypass"). Confidence: MULTI. KB:
 * docs/bk4819/sequences/modulation.md. */
int bk4819_exit_bypass(bk4819_t *ctx);
/** "Flat audio" profile for digital modes, read-modify-write of REG_2B, 31, 47, 4B, 50, 70, 7E
 * (golden "set_flat_audio"); enable = false restores the FM values. KB: sequences/filters.md.
 * Confidence: SINGLE. */
int bk4819_set_flat_audio(bk4819_t *ctx, bool enable);
/** IF selector: REG_3D raw (0 = zero IF, 0x2AAB = 8.46 kHz, ...). KB: registers/REG_3D.md.
 * Confidence: DS. Conflict: C044 (BK4829 only). */
int bk4819_set_if_word(bk4819_t *ctx, uint16_t word);

/** AF RX gain REG_48 = 0xB000 | gain1<<10 | gain2<<4 | dac (gain1 0..3 = 0/-6/-12/-18 dB,
 * gain2 0..63 (0 = mute, (code - 52) / 2 dB), dac 0..15, ~2 dB per step; golden "set_af_gain").
 * KB: features/audio-rx.md. Confidence: MULTI (K5 defaults 0/58/8), DS (fields). */
int bk4819_set_af_gain(bk4819_t *ctx, uint8_t gain1, uint8_t gain2, uint8_t dac);
/** AF RX gain2 code for a gain in half-dB (x2) units: code = 52 + db_x2 clamped to 1..63.
 * Pure. KB: features/audio-rx.md. Confidence: INFER. */
uint8_t bk4819_af_gain2_code_from_db_x2(int db_x2);
/** RX AF filter disables (REG_2B bits 10:8); 1 = disabled. Read-modify-write. Confidence: DS. KB:
 * docs/bk4819/features/audio-rx.md. */
int bk4819_set_rx_af_filters(bk4819_t *ctx, bool hpf300_off, bool lpf3k_off, bool deemph_off);
/** TX AF filter disables (REG_2B bits 2:0). Read-modify-write. Confidence: DS. KB:
 * docs/bk4819/features/audio-tx.md. */
int bk4819_set_tx_af_filters(bk4819_t *ctx, bool hpf300_off, bool lpf1_off, bool preemph_off);
/** AF response coefficient pair adjust, -3..+4 dB (0 = reset values): tx = REG_44/45, else
 * REG_54/55; the 3 kHz word (REG_74 / REG_75) is written for -1, 0, +1..+4 dB only (others
 * leave it). KB: features/audio-tx.md (AF response coefficients). Confidence: SINGLE; 3 kHz
 * words MULTI. Conflict: C024. */
int bk4819_set_af_response(bk4819_t *ctx, bool tx, int8_t db);

/* ------------------------------------------------------------------------------------------ */
/* TX audio, deviation, PA                                                                     */
/* ------------------------------------------------------------------------------------------ */

/** REG_7D = 0xE940 | level, level 0..31 (0.5 dB per step; golden "set_mic_gain").
 * KB: features/audio-tx.md (Mic gain). Confidence: MULTI. */
int bk4819_set_mic_gain(bk4819_t *ctx, uint8_t level);
/** MIC PGA AGC (REG_19 bit 15 cleared = on). Read-modify-write. Conflict: C019. Confidence: DS. KB:
 * docs/bk4819/features/audio-tx.md. */
int bk4819_set_mic_agc(bk4819_t *ctx, bool enable);
/** ALC (REG_4B bit 5 cleared = on). Read-modify-write. Conflict: C055 (BK4829 differs). Confidence:
 * DS. KB: docs/bk4819/features/audio-tx.md. */
int bk4819_set_alc(bk4819_t *ctx, bool enable);
/** TX deviation: REG_40 = (REG_40 & 0xE000) | 0x1000 | (dev & 0x0FFF). The scale in Hz per count
 * is not known from the KB (C047). KB: features/audio-tx.md. Confidence: SINGLE. */
int bk4819_set_tx_deviation(bk4819_t *ctx, uint16_t dev12);
/** TX audio mute: REG_50 = 0xBB20 (mute) / 0x3B20 (golden "tx_audio_mute", "enter_tx_mute"
 * "exit_tx_mute"). KB: sequences/tones.md. Confidence: MULTI. */
int bk4819_tx_audio_mute(bk4819_t *ctx, bool mute);
/** Compander enable (REG_31 bit 3) with REG_28/REG_29 set from mode: 0 off, 1 TX, 2 RX, 3 both.
 * KB: features/compander.md. Confidence: MULTI (values) / SINGLE (procedure). Conflict: C038. */
int bk4819_set_compander(bk4819_t *ctx, uint8_t mode);
/** Pack a compander word: ratio (2 bits) << 14 | zero_db_point (7 bits) << 7 | noise_point (7).
 * Pure. KB: features/compander.md. Confidence: DS. */
uint16_t bk4819_compander_word(uint8_t ratio, uint8_t zero_db, uint8_t noise);

/** REG_36 PA value: (bias << 8) | 0x80 | gain (gain = gain1 << 3 | gain2). Pure.
 * KB: features/tx-power.md. Confidence: MULTI. */
uint16_t bk4819_pa_word(uint8_t bias, uint8_t gain);
/** PA gain byte for a frequency word: 0x08 below 280 MHz, 0x22 at/above. Pure. Confidence: MULTI.
 * KB: docs/bk4819/features/tx-power.md.
 */
uint8_t bk4819_pa_gain_for_word(uint32_t freq_word);
/** Write REG_36 for a bias and frequency word (golden "set_power_amplifier"); bias 0 with
 * word 0 gives the 0x0088 "PA off" idle value. Confidence: MULTI. KB:
 * docs/bk4819/features/tx-power.md. */
int bk4819_set_pa(bk4819_t *ctx, uint8_t bias, uint32_t freq_word);
/** Write raw REG_36. Confidence: DS. KB: docs/bk4819/features/tx-power.md. */
int bk4819_set_pa_raw(bk4819_t *ctx, uint16_t reg36);
/** Vendor output power for PA gains (0..7 each), in 0.01 dBm. Pure (table lookup).
 * KB: features/tx-power.md (power table). Confidence: DS (numbers), INFER (orientation).
 * Conflict: C060 (the 6.06 dBm cell is kept as printed but is probably a misprint). */
int16_t bk4819_pa_power_cdbm(uint8_t gain1, uint8_t gain2);
/** Interpolate a PA bias across a band from calibration points (low, mid, high bias at
 * f_lo, f_mid, f_hi in any common unit). Pure; linear in two segments, clamped outside.
 * NOVEL: the stock code's formula has a known quirk (uses mid-low below mid); this is the
 * plain piecewise-linear form. KB: features/tx-power.md. Confidence: NOVEL. */
uint8_t bk4819_pa_bias_interpolate(uint32_t f, uint32_t f_lo, uint32_t f_mid, uint32_t f_hi,
                                   uint8_t b_lo, uint8_t b_mid, uint8_t b_hi);

/* ------------------------------------------------------------------------------------------ */
/* Squelch, RSSI, noise, glitch                                                                */
/* ------------------------------------------------------------------------------------------ */

/** Cfg with the vendor reset thresholds (72/70, 46/47, 8/32). KB: features/squelch.md. Confidence:
 * DS. */
bk4819_squelch_cfg_t bk4819_squelch_cfg_default(void);
/** Cfg for "squelch off" (always open): rssi 0, noise 127, glitch 255. Confidence: MULTI. KB:
 * docs/bk4819/features/squelch.md. */
bk4819_squelch_cfg_t bk4819_squelch_cfg_off(void);
/**
 * Program thresholds (K5 order): REG_70 = 0, REG_4D = 0xA000 | close_glitch, REG_4E = 0x6F00 |
 * open_glitch, REG_4F = close_noise << 8 | open_noise, REG_78 = open_rssi << 8 | close_rssi,
 * REG_47 = 0x6040. KB: sequences/squelch.md. Confidence: MULTI. Conflict: C026, C027.
 */
int bk4819_set_squelch_thresholds(bk4819_t *ctx, const bk4819_squelch_cfg_t *cfg);
/** set_squelch_thresholds then rx_on (golden "setup_squelch"). Confidence: MULTI. KB:
 * docs/bk4819/features/squelch.md. */
int bk4819_setup_squelch(bk4819_t *ctx, const bk4819_squelch_cfg_t *cfg);
/** Open (0..7) / close (0..3) delay codes in REG_4E<13:11> / <10:9>; unit unknown (C026).
 * Read-modify-write. Confidence: DS (fields). KB: docs/bk4819/features/squelch.md. */
int bk4819_set_squelch_delays(bk4819_t *ctx, uint8_t open_delay, uint8_t close_delay);
/** Squelch measurement mode, REG_77<15:8> (0x88/0xA8 all three, 0xAA rssi+glitch, 0xCC
 * rssi+noise, 0xFF rssi only). Read-modify-write. KB: sequences/squelch.md. Confidence: SINGLE.
 * Conflict: C054 (K5 firmware avoids it). */
int bk4819_set_squelch_mode(bk4819_t *ctx, uint8_t mode_byte);
/** *open = REG_0C bit 1 (1 = open). KB: features/squelch.md. Confidence: MULTI. Conflict: C014. */
int bk4819_squelch_is_open(bk4819_t *ctx, bool *open);
/** Raw REG_0C live status. Confidence: DS. KB: docs/bk4819/features/rssi-noise-glitch.md. */
int bk4819_read_status(bk4819_t *ctx, uint16_t *status);

/** RSSI raw (REG_67 & 0x1FF, 0.5 dB steps). KB: features/rssi-noise-glitch.md. Confidence: MULTI.
 */
int bk4819_read_rssi(bk4819_t *ctx, uint16_t *raw);
/** Ex-noise indicator (REG_65 & 0x7F). Confidence: DS. KB:
 * docs/bk4819/features/rssi-noise-glitch.md. */
int bk4819_read_noise(bk4819_t *ctx, uint8_t *noise);
/** Glitch count (REG_63 & 0xFF). Confidence: DS. KB: docs/bk4819/features/rssi-noise-glitch.md. */
int bk4819_read_glitch(bk4819_t *ctx, uint8_t *glitch);
/** Voice amplitude (REG_64, K5 masks 0x7FFF). Confidence: DS. KB:
 * docs/bk4819/features/rssi-noise-glitch.md. */
int bk4819_read_voice_amplitude(bk4819_t *ctx, uint16_t *amp);
/** AF TX/RX input amplitude in dB (REG_6F & 0x7F; C034 7 bits). Confidence: DS. KB:
 * docs/bk4819/features/rssi-noise-glitch.md. */
int bk4819_read_af_level(bk4819_t *ctx, uint8_t *db);
/** RSSI raw to dBm x 2: raw - 320 (dBm = raw / 2 - 160). Pure. Conflict: C042. Confidence: DS. KB:
 * docs/bk4819/features/rssi-noise-glitch.md. */
static inline int bk4819_rssi_to_dbm_x2(uint16_t raw) {
    return (int)raw - 320;
}
/** dBm x 2 to raw (clamped to 0..511). Pure. Confidence: DS. KB:
 * docs/bk4819/features/rssi-noise-glitch.md. */
uint16_t bk4819_dbm_x2_to_rssi(int dbm_x2);
/** RSSI to whole dBm, rounded toward minus infinity. Pure. Confidence: DS. KB:
 * docs/bk4819/features/rssi-noise-glitch.md. */
static inline int bk4819_rssi_to_dbm(uint16_t raw) {
    return (int)(raw >> 1) - 160;
}
/** Poll REG_63 every 100 us until the glitch count is below 255 (egzumer settle rule);
 * ETIMEOUT after max_polls. KB: features/spectrum-scan.md. Confidence: SINGLE. */
int bk4819_wait_settled(bk4819_t *ctx, uint16_t max_polls);

/* ------------------------------------------------------------------------------------------ */
/* AGC                                                                                         */
/* ------------------------------------------------------------------------------------------ */

/** One gain-table word: lna_short (0..3) << 8 | lna (0..7) << 5 | mixer (0..3) << 3 | pga (0..7).
 * Pure. KB: features/agc.md. Confidence: DS. */
uint16_t bk4819_agc_gain_word(uint8_t lna_short, uint8_t lna, uint8_t mixer, uint8_t pga);
/** Total attenuation of a gain word in dB (vendor scale; C018 follows the vendor scale). Pure.
 * Returns a value <= 0 (0 = max gain). Confidence: DS. KB: docs/bk4819/features/agc.md. */
int bk4819_agc_word_attenuation_db(uint16_t word);
/** Write the K5 default tables, REG_13/12/11/10/14, REG_49 = 0x2A38, REG_7B = 0x8420
 * (golden "init_agc_default"). KB: sequences/agc.md. Confidence: MULTI. */
int bk4819_agc_load_defaults(bk4819_t *ctx);
/** As defaults but REG_14 = 0, REG_49 = 0x1920 (AM without AM fix; golden "init_agc_am"). SINGLE.
 * KB: docs/bk4819/features/agc.md. Confidence: SINGLE.
 */
int bk4819_agc_load_am(bk4819_t *ctx);
/** Write one gain-table entry: index 3..0 -> REG_13..REG_10, -1 -> REG_14. Confidence: DS. KB:
 * docs/bk4819/features/agc.md. */
int bk4819_agc_set_table_entry(bk4819_t *ctx, int8_t index, uint16_t word);
/** RF AGC thresholds REG_49: lo_sel (0..3), high/low in dB (0..127). Confidence: DS. KB:
 * docs/bk4819/features/agc.md. */
int bk4819_agc_set_thresholds(bk4819_t *ctx, uint8_t lo_sel, uint8_t high_db, uint8_t low_db);
/** Auto (true) or fixed-at-index-3 (false) AGC, skipping the write if already so (golden
 * "set_agc"). KB: sequences/agc.md. Confidence: SINGLE. */
int bk4819_set_agc(bk4819_t *ctx, bool enable);
/** Fix the AGC at an index -4..3 (golden "set_agc_fixed_index"). Confidence: SINGLE. KB:
 * docs/bk4819/features/agc.md. */
int bk4819_set_agc_fixed_index(bk4819_t *ctx, int8_t index);
/** Manual RF gain, hawk5 style: gain_index 0 = auto, 1..31 = 31-step table (0..84 dB
 * attenuation) written to REG_13 with fixed index 3 (golden "set_agc_manual_gain").
 * Confidence: SINGLE. KB: docs/bk4819/features/agc.md. */
int bk4819_set_agc_manual_gain(bk4819_t *ctx, uint8_t gain_index);
/** Attenuation in dB of manual gain step 1..31 (0 for out of range). Pure. Confidence: SINGLE. KB:
 * docs/bk4819/features/agc.md. */
uint8_t bk4819_agc_manual_gain_db(uint8_t gain_index);

/** AM-fix state (software AGC for AM; index 0 at boot). */
typedef struct bk4819_am_fix {
    uint8_t index;      /**< table index 0..42 */
    uint16_t prev_rssi; /**< previous raw RSSI (0 = none) */
    uint8_t hold;       /**< hold counter in ticks */
} bk4819_am_fix_t;
/** Reset AM-fix state (also on frequency change: clears RSSI average and hold). KB:
 * docs/bk4819/features/agc.md. Confidence: SINGLE. */
void bk4819_am_fix_reset(bk4819_am_fix_t *st);
/** One 10 ms AM-fix tick (pure): returns the REG_13 word to write (golden "am_fix_tick").
 * KB: features/agc.md (AM fix). Confidence: SINGLE. Conflict: C043 (entry 39 as published). */
uint16_t bk4819_am_fix_step(bk4819_am_fix_t *st, uint16_t rssi_raw);
/** Read RSSI, run bk4819_am_fix_step and write REG_13. Call every 10 ms in AM receive. KB:
 * docs/bk4819/features/agc.md. Confidence: SINGLE. */
int bk4819_am_fix_tick(bk4819_t *ctx, bk4819_am_fix_t *st);

/* ------------------------------------------------------------------------------------------ */
/* AFC                                                                                         */
/* ------------------------------------------------------------------------------------------ */

/** AFC enable (REG_73 bit 4 cleared = on). Read-modify-write. KB: features/afc.md. Confidence:
 * MULTI. */
int bk4819_set_afc_enable(bk4819_t *ctx, bool enable);
/** AFC range level 0 = off, 1..8 (8 - level goes in REG_73<13:11>, 3 bits; C035).
 * Confidence: SINGLE. KB: docs/bk4819/features/afc.md. */
int bk4819_set_afc_range(bk4819_t *ctx, uint8_t level);
/** Signed AFC correction (REG_6D raw). Confidence: SINGLE. Conflict: C033. KB:
 * docs/bk4819/features/afc.md. */
int bk4819_read_afc_offset(bk4819_t *ctx, int16_t *raw);
/** AFC raw to Hz: raw * 10 / 3 (documented default scale, C033). Pure. KB:
 * docs/bk4819/features/afc.md. Confidence: INFER. */
static inline int32_t bk4819_afc_offset_hz(int16_t raw) {
    return ((int32_t)raw * 10) / 3;
}

/* ------------------------------------------------------------------------------------------ */
/* Tone words (pure)                                                                           */
/* ------------------------------------------------------------------------------------------ */

/** Tone-generator word: round(f * 10.32444) (round(f * 10.48576) other family), f in 0.1 Hz.
 * Saturates at 0xFFFF. Pure. KB: sequences/tones.md. Confidence: DS. Conflict: C039 (rounds). */
uint16_t bk4819_tone_word_dhz(uint32_t f_dhz, bk4819_xtal_family_t fam);
/** tone_word_dhz(hz * 10) for the 13/26 MHz family. KB: docs/bk4819/features/tones-selcall.md.
 * Confidence: DS. */
uint16_t bk4819_tone_word_hz(uint32_t hz);
/** CTC1 word: round(f * 20.64888) (round(f * 20.97152) other family), f in 0.1 Hz. Pure.
 * KB: features/ctcss.md (Formulas). Confidence: DS. Conflict: C039. */
uint16_t bk4819_ctcss_word_dhz(uint32_t f_dhz, bk4819_xtal_family_t fam);
/** CTC2 tail-detect word: round(25391 / f_hz) (25000 other family). Pure. Confidence: DS. KB:
 * docs/bk4819/features/ctcss.md. */
uint16_t bk4819_ctcss_tail_detect_word(uint32_t f_hz, bk4819_xtal_family_t fam);

/* ------------------------------------------------------------------------------------------ */
/* CTCSS                                                                                       */
/* ------------------------------------------------------------------------------------------ */

#define BK4819_CTCSS_TONE_COUNT 50u
/** Standard CTCSS tones in 0.1 Hz (67.0 .. 254.1 Hz), ascending. KB: features/ctcss.md. */
extern const uint16_t bk4819_ctcss_tones_dhz[BK4819_CTCSS_TONE_COUNT];
/** Nearest standard tone to a 0.1 Hz value. Pure. KB: docs/bk4819/features/ctcss.md. Confidence:
 * INFER. */
uint16_t bk4819_ctcss_snap_dhz(uint16_t dhz);
/** REG_68 counts to 0.1 Hz (counts / 20.64888, rounded; 0.1 Hz = counts * 0.484289). Pure.
 * KB: features/ctcss.md (Scan readback). Confidence: DS. Conflict: C049 (BK4829 scale). */
uint16_t bk4819_ctcss_counts_to_dhz(uint16_t counts);

/** TX tone: REG_51 = 0x9000 | level, REG_07 = CTC1 word (golden "ctcss_tx_setup"). level 0..127
 * (K5 stock 74). KB: sequences/ctcss.md. Confidence: MULTI. */
int bk4819_ctcss_tx_setup(bk4819_t *ctx, uint16_t f_dhz, uint8_t level);
/** RX detect: REG_51, REG_07 = CTC1, REG_07 = 0x2000 | tail word (55 Hz, 462) (golden
 * "ctcss_rx_setup"). Confidence: SINGLE. KB: docs/bk4819/features/ctcss.md. */
int bk4819_ctcss_rx_setup(bk4819_t *ctx, uint16_t f_dhz, uint8_t level);
/** RX on a channel without sub-tone: CTC1 = 67.0 Hz and the 55 Hz tail detector (golden
 * "ctcss_rx_setup_no_tone"). Confidence: MULTI. KB: docs/bk4819/features/ctcss.md. */
int bk4819_ctcss_rx_setup_no_tone(bk4819_t *ctx, uint8_t level);
/** NOAA 1050 Hz detection: REG_51 = 0x9400 | level, REG_07 = 0x152C (golden
 * "ctcss_rx_setup" with mode_1050). Confidence: MULTI. KB: docs/bk4819/features/ctcss.md. */
int bk4819_ctcss_1050_detect_setup(bk4819_t *ctx, uint8_t level);
/** Sub-tone off: REG_51 = 0 (golden "subtone_disable"). Confidence: MULTI. KB:
 * docs/bk4819/features/ctcss.md. */
int bk4819_subtone_disable(bk4819_t *ctx);
/** Found / lost thresholds REG_52<11:6> / <5:0> (reset 10 / 15), thr_mode bit 12.
 * Read-modify-write. Confidence: DS. KB: docs/bk4819/features/ctcss.md. */
int bk4819_set_ctcss_thresholds(bk4819_t *ctx, uint8_t found, uint8_t lost, bool pct_mode);
/** Clear any pending tail request: REG_52 = 0x028F (golden "tail_clear"). Confidence: MULTI. KB:
 * docs/bk4819/features/ctcss.md. */
int bk4819_tail_clear(bk4819_t *ctx);

typedef enum bk4819_tail_kind {
    BK4819_TAIL_TONE55,    /**< REG_07 = 0x046F then REG_51 */
    BK4819_TAIL_PHASE_120, /**< REG_52 = 0xA28F */
    BK4819_TAIL_PHASE_180, /**< REG_52 = 0xC28F */
    BK4819_TAIL_PHASE_240, /**< REG_52 = 0xE28F */
    BK4819_TAIL_DCS_134_4, /**< REG_52 = 0x828F, REG_51 = 0x8000 | level */
} bk4819_tail_kind_t;
/** Request a squelch-tail at the end of TX (golden "ctcss_tail_tx", "dcs_tail_tx"). level is used
 * for TONE55 / DCS_134_4. KB: features/ctcss.md (Tail elimination). Confidence: MULTI.
 * Conflict: C016 (TX tail word 0x046F on BK4819). */
int bk4819_tail_tx(bk4819_t *ctx, bk4819_tail_kind_t kind, uint8_t level);
/** Arm the CTCSS/CDCSS scan detectors: REG_51 = 0x0300 (golden "subtone_scan_arm"). Caller
 * tunes and turns RX on; for CDCSS also write REG_07 = 0x0AD7. Confidence: MULTI. KB:
 * docs/bk4819/features/ctcss.md. */
int bk4819_subtone_scan_arm(bk4819_t *ctx);
/** Read the CTCSS scan: *found = REG_68<15> clear; *dhz = tone in 0.1 Hz (snapped to the
 * nearest standard tone when snap). Golden "ctcss_scan_result". Confidence: MULTI. KB:
 * docs/bk4819/features/ctcss.md. */
int bk4819_ctcss_scan_result(bk4819_t *ctx, bool snap, bool *found, uint16_t *dhz);

/* ------------------------------------------------------------------------------------------ */
/* CDCSS (DCS)                                                                                 */
/* ------------------------------------------------------------------------------------------ */

/** Decimal-digit octal code (e.g. 23 for DCS 023) to the 9-bit data value; 0xFFFF if any digit
 * is > 7. Pure. KB: features/cdcss.md (Code word construction). Confidence: MULTI. */
uint16_t bk4819_dcs_code9_from_octal(uint16_t octal_digits);
/** 23-bit DCS word for a 9-bit code: data = 0x800 | code9 plus 11 Golay parity bits; inverted
 * complements the 23 bits (XOR 0x7FFFFF). Pure (golden "dcs_codeword"). Confidence: MULTI. KB:
 * docs/bk4819/features/cdcss.md. */
uint32_t bk4819_dcs_codeword(uint16_t code9, bool inverted);
/** Find the standard code in a received (rotation-unaligned) 23-bit word: rotates right up to 23
 * times looking for 100 marker + valid Golay word of a standard code. true + *code9 on success.
 * Pure. KB: features/cdcss.md (Scan readback). Confidence: MULTI. */
bool bk4819_dcs_decode_word(uint32_t word, uint16_t *code9);
/** DCS TX/RX programming (golden "dcs_setup"): REG_51 = 0x8000 | level, REG_07 = 0x0AD7,
 * REG_08 = low12, REG_08 = 0x8000 | high12. KB: sequences/cdcss.md. Confidence: MULTI.
 * Conflict: C015 (mode 0 slot), C048 (polarity bit 13 stays 0 on BK4819). */
int bk4819_dcs_setup(bk4819_t *ctx, uint16_t code9, bool inverted, uint8_t level);
/** Read the CDCSS scan: *found = REG_69<15> clear, *word = 23/24-bit word, *bits24. Golden
 * "dcs_scan_result". Confidence: MULTI. KB: docs/bk4819/features/cdcss.md. */
int bk4819_dcs_scan_result(bk4819_t *ctx, bool *found, uint32_t *word, bool *bits24);
/** Received polarity from REG_0C<15:14>: 1 = positive, 2 = negative, 0 none (golden
 * "dcs_rx_polarity"). Confidence: MULTI (value), DS. KB: docs/bk4819/features/cdcss.md. */
int bk4819_dcs_rx_polarity(bk4819_t *ctx, uint8_t *pol);

/* ------------------------------------------------------------------------------------------ */
/* Interrupts and GPIO                                                                         */
/* ------------------------------------------------------------------------------------------ */

/** REG_3F = mask (events to enable). Confidence: DS. KB:
 * docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_irq_set_mask(bk4819_t *ctx, uint16_t mask);
/** Compose the RX interrupt mask: squelch always (0x000C), + CTCSS (tail, found, lost = 0x04C0),
 * + DCS (0x0700), + VOX (0x0030), + DTMF (0x0800). Pure (golden "set_interrupt_mask_*_rx").
 * Confidence: SINGLE. KB: docs/bk4819/features/interrupts-and-gpio.md. */
uint16_t bk4819_irq_rx_mask(bool ctcss, bool dcs, bool vox, bool dtmf);
/** *pending = REG_0C bit 0. Confidence: MULTI. KB: docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_irq_pending(bk4819_t *ctx, bool *pending);
/** Read flags (REG_02). Vendor order: clear first, then read, see irq_service. Confidence: DS. KB:
 * docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_irq_read(bk4819_t *ctx, uint16_t *flags);
/** Clear the interrupt request: REG_02 = 0. Confidence: DS. KB:
 * docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_irq_clear(bk4819_t *ctx);
/** Service: if REG_0C bit 0, write REG_02 = 0 then read REG_02 into *flags (0 if none pending).
 * KB: features/interrupts-and-gpio.md (Handling procedure). Confidence: MULTI. */
int bk4819_irq_service(bk4819_t *ctx, uint16_t *flags);

/** Drive a GPIO output. bit = REG_33 value bit 0..6 (bit 0 = pin 2 ... bit 6 = pin 28; C010
 * follows pin/bit, not the GPIOn label): REG_33 &= ~(0x0101 << bit) then |= level << bit.
 * Confidence: DS. KB: docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_gpio_set_output(bk4819_t *ctx, uint8_t bit, bool level);
/** Route an internal signal to a pin: type 0 = REG_33 level, 1 irq, 2 squelch, 3 VOX, 4 CxCSS
 * compare, 5 CTCSS, 6 CDCSS, 7 tail, 8 DTMF flag, 9 CxCSS wave. bit as above (nibble in
 * REG_34 for bits 0..3, REG_35 for 4..6). Read-modify-write. Confidence: DS. KB:
 * docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_gpio_set_function(bk4819_t *ctx, uint8_t bit, uint8_t type);
/** Read the 7 GPIO input levels (REG_0A<6:0>, same bit order as REG_33); the pin must have its
 * output disabled (use gpio_set_input first). Confidence: DS. KB:
 * docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_gpio_read_inputs(bk4819_t *ctx, uint8_t *levels);
/** Disable the output of a pin so it can be read (REG_33 |= 0x100 << bit). Confidence: DS. KB:
 * docs/bk4819/features/interrupts-and-gpio.md. */
int bk4819_gpio_set_input(bk4819_t *ctx, uint8_t bit);

/* ------------------------------------------------------------------------------------------ */
/* DTMF, tones, 5-tone                                                                         */
/* ------------------------------------------------------------------------------------------ */

/** DTMF symbol character ('0'-'9','A'-'D','*','#') to row/column tone words. false if invalid.
 * Pure. KB: features/dtmf.md (TX tone pairs). Confidence: MULTI. */
bool bk4819_dtmf_tone_words(char symbol, uint16_t *row, uint16_t *col);
/** Symbol code 0..15 (decoder output) to character ("0123456789ABCD*#"). Pure. KB:
 * docs/bk4819/features/dtmf.md. Confidence: MULTI. */
char bk4819_dtmf_code_to_char(uint8_t code);
/** REG_71 = row, REG_72 = column (golden "dtmf_set_symbol"). Confidence: MULTI. KB:
 * docs/bk4819/features/dtmf.md. */
int bk4819_dtmf_set_symbol(bk4819_t *ctx, char symbol);
/** Load the 16 decoder coefficients: REG_09 = n << 12 | c[n] (golden "dtmf_load_coefficients"). KB:
 * docs/bk4819/features/dtmf.md. Confidence: MULTI. */
int bk4819_dtmf_load_coefficients(bk4819_t *ctx);
/** Enable decoder: REG_21 = 0x06D8, REG_24 = 0x8000 | thr << 7 | 0x70 | max_symbols (golden
 * "dtmf_rx_enable"; thr 24, max 14 = 0x8C7E). KB: features/dtmf.md. Confidence: MULTI.
 * Conflict: C041 (threshold is a parameter). */
int bk4819_dtmf_rx_enable(bk4819_t *ctx, uint8_t threshold, uint8_t max_symbols);
/** REG_24 = 0 (golden "dtmf_rx_disable"). Confidence: MULTI. KB: docs/bk4819/features/dtmf.md. */
int bk4819_dtmf_rx_disable(bk4819_t *ctx);
/** Read decoded symbol REG_0B<11:8> as a character (golden "dtmf_rx_symbol"). Confidence: MULTI.
 * KB: docs/bk4819/features/dtmf.md. */
int bk4819_dtmf_rx_symbol(bk4819_t *ctx, char *symbol);
/** One digit on air, K5 order (golden "dtmf_play_digit"): REG_21, REG_24 decoder config, mute,
 * route (loopback = beep route 3), REG_70 = both tones with gain (0..127), REG_30 = 0xC3FA,
 * 50 ms, REG_71/72, unmute. The caller holds the digit time then calls bk4819_tx_audio_mute
 * or bk4819_dtmf_tx_end. Confidence: SINGLE. KB: docs/bk4819/features/dtmf.md. */
int bk4819_dtmf_play_digit(bk4819_t *ctx, char symbol, bool loopback, uint8_t gain);
/** End of DTMF TX (golden "dtmf_tx_end"): mute, route mute, REG_70 = 0, REG_24 = 0,
 * REG_30 = 0xC1FE, unmute. Confidence: SINGLE. KB: docs/bk4819/features/dtmf.md. */
int bk4819_dtmf_tx_end(bk4819_t *ctx);

/** Tone 1 on: REG_70 = 0x8000 | gain << 8 (gain 0..127), REG_71 = word. Confidence: SINGLE. KB:
 * docs/bk4819/features/tones-selcall.md. */
int bk4819_tone1_set(bk4819_t *ctx, uint16_t word, uint8_t gain);
/** Tones off: REG_70 = 0. Confidence: MULTI. KB: docs/bk4819/features/tones-selcall.md. */
int bk4819_tones_off(bk4819_t *ctx);
/** Single tone on air (golden "tx_single_tone"): mute, REG_70, REG_71, route (loopback = 3, else
 * 0), REG_30 = 0xC3FA, 50 ms, unmute. KB: sequences/tones.md. Confidence: SINGLE. */
int bk4819_tx_single_tone(bk4819_t *ctx, uint16_t hz, uint8_t gain, bool loopback);
/** Roger beep (golden "roger_beep"): two tones of ms_each ms, then tones off and voice TX path;
 * tone1/tone2 in Hz, REG_70 gain 96 (K5). KB: sequences/tones.md. Confidence: SINGLE. */
int bk4819_roger_beep(bk4819_t *ctx, uint16_t tone1_hz, uint16_t tone2_hz, uint16_t ms_each);
/** Local-only beep (no RF), vendor key tone: route 3, REG_70 = 0xC000 | gain<<8, mute, REG_30 = 0
 * then 0x0302, REG_71 = word, unmute. KB: features/tones-selcall.md (Local-only tone). Confidence:
 * DS/MULTI. */
int bk4819_beep_local_start(bk4819_t *ctx, uint16_t hz, uint8_t gain);
/** Stop a local beep: REG_30 = 0, REG_47 = 0x6140, REG_70 = 0. Confidence: DS. KB:
 * docs/bk4819/features/tones-selcall.md. */
int bk4819_beep_local_stop(bk4819_t *ctx);

/** Vendor 5-tone symbol word (symbol 0..14, 141 Hz plan). Pure; 0 for invalid. KB:
 * features/tones-selcall.md. Confidence: SINGLE. */
uint16_t bk4819_five_tone_word(uint8_t symbol);
/** Send 5-tone symbols (golden "five_tone_tx"), tone_ms per symbol. Confidence: SINGLE. KB:
 * docs/bk4819/features/tones-selcall.md. */
int bk4819_five_tone_tx(bk4819_t *ctx, const uint8_t *symbols, size_t n, uint16_t tone_ms);
/** Enable 5-tone RX (golden "five_tone_rx_enable"): 15 coefficients, REG_21 = 0x06FD,
 * REG_24 = 0x802E | thr << 7. Confidence: SINGLE. KB: docs/bk4819/features/tones-selcall.md. */
int bk4819_five_tone_rx_enable(bk4819_t *ctx, uint8_t threshold);

/* ------------------------------------------------------------------------------------------ */
/* Scrambler, VOX                                                                              */
/* ------------------------------------------------------------------------------------------ */

/** K5 scrambler word for step n (0..9 = 2600..3500 Hz): 0x68DC + n * 0x408. Pure. Confidence:
 * MULTI. KB: docs/bk4819/features/scrambler.md. */
uint16_t bk4819_scrambler_word_step(uint8_t step);
/** Scrambler word for an inversion frequency in Hz (same as tone word; golden "scrambler_word").
 * KB: docs/bk4819/features/scrambler.md. Confidence: SINGLE. */
uint16_t bk4819_scrambler_word_hz(uint16_t hz);
/** Enable: REG_31 |= 2 then REG_71 = word (golden "scrambler_enable", "scrambler_enable_hz").
 * KB: sequences/scrambler.md. Confidence: MULTI. */
int bk4819_scrambler_enable_word(bk4819_t *ctx, uint16_t word);
int bk4819_scrambler_enable_step(bk4819_t *ctx, uint8_t step);
int bk4819_scrambler_enable_hz(bk4819_t *ctx, uint16_t hz);
/** Disable: REG_31 &= ~2 (golden "scrambler_disable"). Confidence: MULTI. KB:
 * docs/bk4819/features/scrambler.md. */
int bk4819_scrambler_disable(bk4819_t *ctx);

/** Enable VOX (K5 constants): REG_46 = 0xA000 | on, REG_79 = 0x1800 | off, REG_7A = 0x289A,
 * REG_31 |= 4. Thresholds are 11-bit. KB: features/vox.md. Confidence: MULTI.
 * Conflict: C036 (delay unit). */
int bk4819_vox_enable(bk4819_t *ctx, uint16_t on_threshold, uint16_t off_threshold);
/** Disable VOX: REG_31 &= ~4. Confidence: SINGLE. KB: docs/bk4819/features/vox.md. */
int bk4819_vox_disable(bk4819_t *ctx);
/** Off-delay REG_7A<15:12> = ms / 128 (0..15). Read-modify-write. Conflict: C036. Confidence: DS.
 * KB: docs/bk4819/features/vox.md.
 */
int bk4819_vox_set_delay_ms(bk4819_t *ctx, uint16_t ms);
/** *active = REG_0C bit 2. Confidence: DS. KB: docs/bk4819/features/vox.md. */
int bk4819_vox_active(bk4819_t *ctx, bool *active);

/* ------------------------------------------------------------------------------------------ */
/* FSK modem                                                                                   */
/* ------------------------------------------------------------------------------------------ */

/** Plain FSK configure (aircopy style; golden "fsk_configure"): REG_70 = 0x00E0, REG_72 = baud
 * word, REG_58 = 0x00C1, REG_5C = 0x5665 (CRC) / 0x5625, REG_5D = (bytes - 1) << 8. bytes 1..2048.
 * KB: features/fsk.md, sequences/fsk.md. Confidence: MULTI. Conflict: C028, C030 (N - 1). */
int bk4819_fsk_configure(bk4819_t *ctx, uint16_t baud, uint16_t bytes, bool crc);
/** Idle between packets (golden "fsk_reset"): REG_3F = 0, REG_59 = 0x0068, delay_ms, REG_30 = 0.
 * KB: docs/bk4819/features/fsk.md. Confidence: MULTI. */
int bk4819_fsk_reset(bk4819_t *ctx, uint16_t delay_ms);
/** Stop the modem: REG_70 = 0, REG_58 = 0. KB: docs/bk4819/features/fsk.md. Confidence: SINGLE. */
int bk4819_fsk_stop(bk4819_t *ctx);
/** Sync bytes (sent b0 first): REG_5A = b0 << 8 | b1, REG_5B = b2 << 8 | b3. Confidence: DS. KB:
 * docs/bk4819/features/fsk.md. */
int bk4819_fsk_set_sync(bk4819_t *ctx, uint8_t b0, uint8_t b1, uint8_t b2, uint8_t b3);
/** Preamble length (1..16 bytes) and sync length (2 or 4) written to REG_59 idle word; other
 * REG_59 bits cleared. Confidence: DS. KB: docs/bk4819/features/fsk.md. */
int bk4819_fsk_set_framing(bk4819_t *ctx, uint8_t preamble_bytes, uint8_t sync_bytes);
/** FIFO thresholds REG_5E: TX almost-empty (words), RX almost-full (words 1..7). Confidence: DS.
 * KB: docs/bk4819/features/fsk.md. */
int bk4819_fsk_set_fifo_thresholds(bk4819_t *ctx, uint8_t tx_almost_empty, uint8_t rx_almost_full);
int bk4819_fsk_clear_tx_fifo(bk4819_t *ctx);
int bk4819_fsk_clear_rx_fifo(bk4819_t *ctx);
/** Push words to the TX FIFO (REG_5F); first byte on air is the low byte of word 0. KB:
 * docs/bk4819/features/fsk.md. Confidence: MULTI. */
int bk4819_fsk_fifo_write(bk4819_t *ctx, const uint16_t *words, size_t n);
int bk4819_fsk_fifo_read(bk4819_t *ctx, uint16_t *words, size_t n);
/**
 * Send a packet (golden "fsk_tx_packet"): 20 ms, REG_3F = 0x8000, clear TX FIFO, write words,
 * 20 ms, REG_59 = 0x2868 (scrambled) / 0x0868, poll REG_0C<0> every 5 ms (<= 200 polls),
 * REG_02 = 0, 20 ms, then fsk_reset. Radio must already be in TX with sub-tone off. Returns
 * ETIMEOUT if the finish interrupt never came (cleanup still runs). Confidence: MULTI.
 * KB: docs/bk4819/features/fsk.md.
 */
int bk4819_fsk_tx_packet(bk4819_t *ctx, const uint16_t *words, size_t n, bool scramble);
/** Start packet reception (golden "fsk_rx_start"): fsk_reset (30 ms),
 * REG_02 = 0, REG_3F = 0, rx_on, REG_3F = 0x3000, clear RX FIFO, REG_59 = 0x3068 / 0x1068. KB:
 * docs/bk4819/features/fsk.md. Confidence: SINGLE. */
int bk4819_fsk_rx_start(bk4819_t *ctx, bool scramble);
/**
 * Service the RX interrupt (golden "fsk_rx_service"): while REG_0C<0>: REG_02 = 0, read REG_02;
 * almost-full -> read `almost_full_words` words; finished -> read `finish_words` words; sync flag
 * is reported. Words go to out[] (up to max); *n = words stored; *flags = OR of REG_02 flags.
 * Confidence: MULTI.
 * KB: docs/bk4819/features/fsk.md.
 */
int bk4819_fsk_rx_service(bk4819_t *ctx, uint8_t almost_full_words, uint8_t finish_words,
                          uint16_t *out, size_t max, size_t *n, uint16_t *flags);
/** CRC indicator from a REG_0B value; vendor polarity (1 = pass) when vendor_polarity is true,
 * K5 AirCopy polarity (0 = pass) otherwise. Pure. Conflict: C017. KB: docs/bk4819/features/fsk.md.
 * Confidence: SINGLE. */
bool bk4819_fsk_crc_ok(uint16_t reg0b, bool vendor_polarity);
/** Roger MDC FFSK burst (golden "fsk_roger_burst"), 7-word table, wait_ms after TX enable.
 * KB: sequences/fsk.md. Confidence: MULTI. Conflict: C029. */
int bk4819_fsk_roger_burst(bk4819_t *ctx, uint16_t wait_ms);
/** MDC1200 receive setup (golden "mdc1200_rx_setup"). Confidence: SINGLE. KB:
 * docs/bk4819/features/fsk.md. */
int bk4819_mdc1200_rx_setup(bk4819_t *ctx);
/** MDC1200 transmit setup: FFSK 1200/1800 TX (REG_58 = 0x3C03), no sync, CRC off, REG_5D =
 * (bytes - 1) << 8, TX filters off (REG_2B = 0x0005), sub-tone off. The MDC1200 frame
 * (convolutional code, CRC, bit differential coding) is NOT built here: the KB does not specify it
 * fully. KB: features/fsk.md (MDC1200). Confidence: SINGLE. */
int bk4819_mdc1200_tx_setup(bk4819_t *ctx, uint16_t bytes);
/** APRS AFSK 1200 receive setup (golden "aprs_rx_setup"). Confidence: SINGLE. KB:
 * docs/bk4819/features/fsk.md. */
int bk4819_aprs_rx_setup(bk4819_t *ctx);

/* ------------------------------------------------------------------------------------------ */
/* Frequency counter and RSSI sweep                                                            */
/* ------------------------------------------------------------------------------------------ */

/** Start the hardware frequency counter: REG_32 = 0x0245 | time << 14 (time 0..3 =
 * 0.2/0.4/0.8/1.6 s). KB: features/spectrum-scan.md. Confidence: MULTI. Conflict: C022. */
int bk4819_freqcount_start(bk4819_t *ctx, uint8_t time);
/** Stop: REG_32 = 0x0244. KB: docs/bk4819/features/spectrum-scan.md. Confidence: DS. */
int bk4819_freqcount_stop(bk4819_t *ctx);
/** *busy = REG_0D<15>; when not busy *word = REG_0D<10:0> << 16 | REG_0E (10 Hz units). KB:
 * docs/bk4819/features/spectrum-scan.md. Confidence: DS. */
int bk4819_freqcount_read(bk4819_t *ctx, bool *busy, uint32_t *word);

/** RSSI sweep configuration. */
typedef struct bk4819_sweep_cfg {
    uint32_t start_word; /**< first frequency word (10 Hz units) */
    uint32_t step_word;  /**< step in words */
    uint16_t count;      /**< number of points */
    uint16_t settle_us;  /**< fixed dwell after the VCO retrigger */
    bool wait_glitch;    /**< additionally poll REG_63 (<255) before reading, 8 polls max */
    bool discard_first;  /**< read and drop one RSSI after settling (stale first sample) */
} bk4819_sweep_cfg_t;
/**
 * RSSI sweep helper: for each point write the frequency, retrigger the VCO (read REG_30, write 0,
 * write it back), dwell, optional glitch poll, read RSSI raw into out[i]. Radio must be in RX;
 * LNA path GPIOs are the caller's job. KB: features/spectrum-scan.md. Confidence: SINGLE.
 * NOVEL: composition of the documented retune/settle/read pieces into one loop.
 */
int bk4819_rssi_sweep(bk4819_t *ctx, const bk4819_sweep_cfg_t *cfg, uint16_t *out);

#ifdef __cplusplus
}
#endif

#endif /* BK4819_H */
