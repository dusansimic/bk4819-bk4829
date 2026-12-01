/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */

/**
 * @file bk4829.h
 * BK4829 reference driver (clean-room, from the knowledge base in docs/).
 *
 * Conventions (reference/DESIGN.md): the first argument is the context; functions that touch
 * the bus return BK48XX_OK or a negative BK48XX_E* code; pure computations (`*_word`,
 * `*_to_*`) have no bus access. Units are in the names: _hz, _dhz (0.1 Hz), _db_x2 (0.5 dB),
 * _dbm_x2, _ms, _us. All words assume the default 26 MHz crystal.
 *
 * Sequence-level functions follow docs/bk4829/sequences/<name>.md; where stock firmware families
 * differ the function takes a style enum, and the choice is documented in the function
 * comment. Differences to the BK4819 are in docs/bk4829/diff-vs-bk4819.md.
 */
#ifndef BK4829_H
#define BK4829_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bk4829_regs.h"
#include "bk48xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Driver context. The application owns the storage. No register shadows are needed: every
 *  BK4829 register is readable (diff-vs-bk4819.md section 1). */
typedef struct bk4829 {
    const bk48xx_hal_t *hal;
} bk4829_t;

/* ----------------------------------------------------------------------------------------
 * Limits (driver configuration, not chip enforcement; conflicts.md C002)
 * -------------------------------------------------------------------------------------- */
#define BK4829_FREQ_LOW_MIN_HZ 18000000u
#define BK4829_FREQ_LOW_MAX_HZ 580000000u
#define BK4829_FREQ_HIGH_MIN_HZ 760000000u
#define BK4829_FREQ_HIGH_MAX_HZ 1160000000u
#define BK4829_CHIP_ID 0x4829u
/** CTCSS scan readout counts per Hz x 1000. CONFLICT C049: 20380 (bench, default) or 20649
 *  (vendor 20.64888). */
#define BK4829_CTCSS_SCAN_SCALE_BENCH 20380u
#define BK4829_CTCSS_SCAN_SCALE_VENDOR 20649u
/** Default REG_24 DTMF decoder word (K1 / Ferrite, conflicts.md C041); BK4819/RT-470X use 0x8C7F.
 */
#define BK4829_REG24_DTMF_DEFAULT 0x87FFu

/* ----------------------------------------------------------------------------------------
 * Enumerations
 * -------------------------------------------------------------------------------------- */
typedef enum {
    BK4829_INIT_K1,    /**< K1 / K5v3 / K10 Pro stock table (default recommendation) */
    BK4829_INIT_RT950, /**< RT-950 Pro stock table */
} bk4829_init_variant_t;

typedef enum {
    BK4829_RX_K1,      /**< REG_37 = 0x9F1F, REG_30 = 0, 0xBFF1 */
    BK4829_RX_K1_FAST, /**< same without the REG_37 write (receiver already on) */
    BK4829_RX_RT950,   /**< REG_30 = 0x0200, 50 us, 0xBFF1 (keeps the AF DAC: no click) */
} bk4829_rx_style_t;

typedef enum { BK4829_DEMOD_FM, BK4829_DEMOD_AM } bk4829_demod_t;
typedef enum {
    BK4829_PROFILE_K1,    /**< also writes REG_2F; AM REG_2B = 0x0400 (C046 default) */
    BK4829_PROFILE_RT950, /**< no REG_2F; AM REG_2B = 0x0500 */
} bk4829_demod_profile_t;

typedef enum {
    BK4829_BW_WIDE,         /**< 0x3028 */
    BK4829_BW_NARROW_K1,    /**< 0x4048 */
    BK4829_BW_NARROW_RT950, /**< 0x4008 */
    BK4829_BW_6K25,         /**< 0x2058 */
} bk4829_bw_preset_t;

typedef enum {
    BK4829_TX_OFF_RT950,  /**< clear REG_36 bit 7, REG_30 = 0 */
    BK4829_TX_OFF_K10PRO, /**< REG_36 = 0, REG_30 = 0, REG_50 = muted, REG_36 = 0x0022 */
} bk4829_tx_off_style_t;

typedef enum { BK4829_SQL_ORDER_K1, BK4829_SQL_ORDER_RT950 } bk4829_sql_order_t;

typedef enum {
    BK4829_TAIL_DCS_134HZ,
    BK4829_TAIL_SHIFT_120,
    BK4829_TAIL_SHIFT_180,
    BK4829_TAIL_SHIFT_240,
    BK4829_TAIL_TONE_55HZ,
} bk4829_tail_t;

/* ----------------------------------------------------------------------------------------
 * Context, raw access, identity, power
 * -------------------------------------------------------------------------------------- */

/**
 * Bind a context to a HAL. Returns BK48XX_EINVAL for NULL arguments. No bus access.
 *
 * KB: reference/DESIGN.md (Driver context)
 * Confidence: n/a (no chip behaviour)
 */
int bk4829_attach(bk4829_t *dev, const bk48xx_hal_t *hal);

/** Raw register read. KB: docs/common/serial-bus.md. Confidence: MULTI. */
int bk4829_read_reg(bk4829_t *dev, uint8_t reg, uint16_t *val);
/**
 * Raw register write.
 *
 * KB: docs/common/serial-bus.md; docs/bk4829/diff-vs-bk4819.md (1)
 * Confidence: MULTI
 */
int bk4829_write_reg(bk4829_t *dev, uint8_t reg, uint16_t val);
/**
 * Read-modify-write: reg = (reg & ~mask) | (val & mask).
 *
 * KB: docs/common/serial-bus.md; docs/bk4829/diff-vs-bk4819.md (1)
 * Confidence: MULTI
 */
int bk4829_modify_reg(bk4829_t *dev, uint8_t reg, uint16_t mask, uint16_t val);

/**
 * Read REG_00 (chip id, bit 15 is the reset bit and reads 0).
 *
 * KB: docs/bk4829/sequences/init.md (1)
 * Confidence: MULTI
 */
int bk4829_read_chip_id(bk4829_t *dev, uint16_t *id);
/**
 * BK48XX_OK when REG_00 reads 0x4829, BK48XX_EINVAL when another value is read.
 *
 * KB: docs/bk4829/sequences/init.md (1)
 * Confidence: MULTI
 */
int bk4829_probe(bk4829_t *dev);
/**
 * Soft reset: REG_00 = 0x8000 then 0x0000.
 *
 * KB: docs/bk4829/sequences/set-frequency.md (reset vector)
 * Confidence: MULTI
 */
int bk4829_reset(bk4829_t *dev);
/**
 * Reset plus the stock register table of the chosen family. Includes the sixteen REG_09
 * coefficients for the K1 table. Leaves the receiver off (REG_30 untouched = 0).
 *
 * KB: docs/bk4829/sequences/init.md (2, 3, 5)
 * Confidence: MULTI
 * Conflict: C019 (REG_19 0x1041 written as stock), C044 (REG_1D = 0xE555 as stock)
 */
int bk4829_init(bk4829_t *dev, bk4829_init_variant_t variant);
/**
 * Light idle: REG_30 = 0 (REG_37 stays on).
 *
 * KB: docs/bk4829/sequences/init.md (4); docs/bk4829/sequences/set-frequency.md (power vectors)
 * Confidence: MULTI
 */
int bk4829_idle(bk4829_t *dev);
/**
 * Deep sleep (~30 uA): REG_30 = 0, REG_37 = 0x1D00. Registers are kept.
 *
 * KB: docs/bk4829/sequences/init.md (4); docs/bk4829/sequences/set-frequency.md (power vectors)
 * Confidence: MULTI
 */
int bk4829_sleep(bk4829_t *dev);
/**
 * Wake: REG_37 = 0x9D1F; follow with bk4829_rx_on. Waits settle_us afterwards (stock 0;
 * Ferrite 2000).
 *
 * KB: docs/bk4829/sequences/init.md (4); docs/bk4829/sequences/set-frequency.md (power vectors)
 * Confidence: MULTI
 */
int bk4829_wake(bk4829_t *dev, uint32_t settle_us);

/* ----------------------------------------------------------------------------------------
 * Frequency
 * -------------------------------------------------------------------------------------- */

/**
 * Pure: frequency word in 10 Hz units (truncating).
 *
 * KB: docs/bk4829/sequences/set-frequency.md; docs/common/frequency-synthesis.md
 * Confidence: DS
 */
uint32_t bk4829_freq_to_word(uint32_t hz);
/**
 * Pure: true inside 18-580 or 760-1160 MHz.
 *
 * KB: docs/bk4829/overview.md; docs/bk4829/diff-vs-bk4819.md (2);
 * docs/bk4829/sequences/set-frequency.md Confidence: DS Conflict: C002
 */
bool bk4829_freq_valid(uint32_t hz);
/**
 * REG_38 = low word, REG_39 = high word. BK48XX_EINVAL when !bk4829_freq_valid().
 *
 * KB: docs/bk4829/overview.md; docs/bk4829/diff-vs-bk4819.md (2);
 * docs/bk4829/sequences/set-frequency.md Confidence: DS Conflict: C002
 */
int bk4829_set_frequency(bk4829_t *dev, uint32_t hz);
/**
 * Same without the range check (580-760 MHz gap and above 1160 MHz are undocumented).
 *
 * KB: docs/bk4829/sequences/set-frequency.md; docs/common/frequency-synthesis.md
 * Confidence: DS
 */
int bk4829_set_frequency_unchecked(bk4829_t *dev, uint32_t hz);
/**
 * Pure: REG_3B value for a signed trim in 5 Hz steps, (0x5880 + trim) mod 65536.
 *
 * KB: docs/common/frequency-synthesis.md (REG_3B/3C, frequency trim)
 * Confidence: MULTI
 */
uint16_t bk4829_xtal_trim_word(int16_t trim);
/**
 * REG_3B = bk4829_xtal_trim_word(trim).
 *
 * KB: docs/common/frequency-synthesis.md (REG_3B/3C, frequency trim)
 * Confidence: MULTI
 */
int bk4829_set_xtal_trim(bk4829_t *dev, int16_t trim);

/* ----------------------------------------------------------------------------------------
 * Receive path: bandwidth, demodulator, AF
 * -------------------------------------------------------------------------------------- */

/**
 * Pure: REG_43 word from fields (codes per docs/bk4829/registers/REG_43.md). mode: 0 = 12.5,
 * 1 = 6.25, 2 = 25 kHz. Bit 3 is set (undocumented, set in every stock word).
 *
 * KB: docs/bk4829/features/filters-bandwidth.md; docs/bk4829/registers/REG_43.md
 * Confidence: DS (fields), MULTI (preset words)
 */
uint16_t bk4829_bw_word(uint8_t rf_code, uint8_t weak_code, uint8_t lpf2_code, uint8_t mode,
                        bool demod_gain_6db);
/**
 * Pure: RF filter corner in Hz for REG_43 codes 0..7 (2000..5500), doubled when requested.
 *
 * KB: docs/bk4829/features/filters-bandwidth.md; docs/bk4829/registers/REG_43.md
 * Confidence: DS (fields), MULTI (preset words)
 */
uint32_t bk4829_rf_filter_hz(uint8_t code, bool doubled);
/**
 * Write REG_43 with a preset.
 *
 * KB: docs/bk4829/features/filters-bandwidth.md; docs/bk4829/registers/REG_43.md
 * Confidence: DS (fields), MULTI (preset words)
 */
int bk4829_set_bandwidth(bk4829_t *dev, bk4829_bw_preset_t preset);
/**
 * Write REG_43 with a computed word.
 *
 * KB: docs/bk4829/features/filters-bandwidth.md; docs/bk4829/registers/REG_43.md
 * Confidence: DS (fields), MULTI (preset words)
 */
int bk4829_set_bandwidth_word(bk4829_t *dev, uint16_t word);

/**
 * FM/AM demodulator: REG_31 bit 0, REG_42, REG_2A, REG_2B (and REG_2F for the K1 profile).
 *
 * KB: docs/bk4829/sequences/rx.md (3)
 * Confidence: MULTI (REG_2F SINGLE)
 * Conflict: C046
 */
int bk4829_set_demodulator(bk4829_t *dev, bk4829_demod_t mode, bk4829_demod_profile_t profile);
/**
 * AF route: REG_47 = 0x6042 | (route << 8).
 *
 * KB: docs/bk4829/sequences/rx.md (4); docs/bk4829/registers/REG_47.md
 * Confidence: MULTI
 */
int bk4829_set_af_route(bk4829_t *dev, uint8_t route);
/**
 * REG_47 while keyed (0x6142).
 *
 * KB: docs/bk4829/sequences/rx.md (4); docs/bk4829/registers/REG_47.md
 * Confidence: MULTI
 */
int bk4829_set_af_route_keyed(bk4829_t *dev);
/**
 * Pure: AF RX gain2 in 0.5 dB units for a code (REG_48 <9:4>): (code - 56), range -28..+3.5 dB
 * (code 0 = -28 dB).
 *
 * KB: docs/bk4829/registers/REG_48.md; docs/bk4829/sequences/rx.md (4)
 * Confidence: DS (range), SINGLE (stock level)
 */
int bk4829_af_gain2_db_x2(uint8_t code);
/**
 * REG_48: gain2 code (0..63) and DAC gain (0..15); bits 15:10 are preserved.
 *
 * KB: docs/bk4829/registers/REG_48.md; docs/bk4829/sequences/rx.md (4)
 * Confidence: DS (range), SINGLE (stock level)
 */
int bk4829_set_rx_audio_level(bk4829_t *dev, uint8_t gain2, uint8_t dac_gain);
/**
 * REG_2B RX/TX filter disables. Pass BK4829_REG_2B_*_MASK bits (1 = filter off); only those
 * bits are changed.
 *
 * KB: docs/bk4829/features/filters-bandwidth.md (AF filters)
 * Confidence: DS
 */
int bk4829_set_af_filters(bk4829_t *dev, uint16_t mask, uint16_t disabled);

/**
 * RX on in the chosen style (see bk4829_rx_style_t).
 *
 * KB: docs/bk4829/sequences/rx.md (1); docs/bk4829/sequences/set-frequency.md
 * Confidence: MULTI
 */
int bk4829_rx_on(bk4829_t *dev, bk4829_rx_style_t style);
/**
 * RX off: REG_30 = 0.
 *
 * KB: docs/bk4829/sequences/rx.md (1); docs/bk4829/sequences/set-frequency.md
 * Confidence: MULTI
 */
int bk4829_rx_off(bk4829_t *dev);
/**
 * set_frequency + rx_on (RX_K1 / RX_K1_FAST / RX_RT950 retune).
 *
 * KB: docs/bk4829/sequences/rx.md (1); docs/bk4829/sequences/set-frequency.md
 * Confidence: MULTI
 */
int bk4829_tune_rx(bk4829_t *dev, uint32_t hz, bk4829_rx_style_t style);

/* ----------------------------------------------------------------------------------------
 * Squelch and measurements
 * -------------------------------------------------------------------------------------- */
typedef struct bk4829_squelch_cfg {
    uint8_t rssi_open, rssi_close;     /**< raw 0.5 dB steps (REG_78) */
    uint8_t noise_open, noise_close;   /**< 7 bit ex-noise (REG_4F) */
    uint8_t glitch_open, glitch_close; /**< REG_4E<7:0>, REG_4D<7:0> */
} bk4829_squelch_cfg_t;

/** Vendor reset thresholds: RSSI 0x48/0x46, noise 0x2E/0x2F, glitch 0x08/0x20. */
extern const bk4829_squelch_cfg_t bk4829_squelch_default;

/**
 * Pure: REG_4E word from delays (open <15:12>, close <11:8>) and open glitch.
 *
 * KB: docs/bk4829/features/squelch.md; docs/bk4829/sequences/rx.md (5)
 * Confidence: DS (fields), MULTI (K1 order), SINGLE (RT-950 order)
 */
uint16_t bk4829_sql_delay_word(uint8_t open_delay, uint8_t close_delay, uint8_t glitch_open);
/**
 * Program the thresholds. K1 order: REG_70 = 0, 4D, 4E (0x6F00 | glitch), 4F, 78, REG_47 mute.
 * RT950 order: 78, 4F, then read-modify-write of 4D and 4E<7:0>.
 *
 * KB: docs/bk4829/features/squelch.md; docs/bk4829/sequences/rx.md (5)
 * Confidence: DS (fields), MULTI (K1 order), SINGLE (RT-950 order)
 */
int bk4829_program_squelch(bk4829_t *dev, const bk4829_squelch_cfg_t *cfg,
                           bk4829_sql_order_t order);
/**
 * RMW REG_4E<15:12> only (stock 3 receive; 0 for scan steps, Ferrite).
 *
 * KB: docs/bk4829/features/squelch.md; docs/bk4829/sequences/rx.md (5)
 * Confidence: DS (fields), MULTI (K1 order), SINGLE (RT-950 order)
 */
int bk4829_set_squelch_open_delay(bk4829_t *dev, uint8_t delay);
/**
 * RMW REG_4E<11:8> only.
 *
 * KB: docs/bk4829/features/squelch.md; docs/bk4829/sequences/rx.md (5)
 * Confidence: DS (fields), MULTI (K1 order), SINGLE (RT-950 order)
 */
int bk4829_set_squelch_close_delay(bk4829_t *dev, uint8_t delay);
/**
 * REG_77<15:8> mode byte (INFER by BK4819 analogy: 0x88/0xA8, 0xAA, 0xCC, 0xFF); low byte kept.
 *
 * KB: docs/bk4829/features/squelch.md (REG_77)
 * Confidence: INFER
 * Conflict: C054
 */
int bk4829_set_squelch_mode(bk4829_t *dev, uint8_t mode);
/**
 * REG_0C<1>: true = open.
 *
 * KB: docs/bk4829/features/squelch.md (Detecting squelch open)
 * Confidence: SINGLE
 * Conflict: C045
 */
int bk4829_squelch_is_open(bk4829_t *dev, bool *open);

/** Debounced squelch state for polling REG_0C<1> (conflicts.md C045). Caller owns the storage. */
typedef struct bk4829_sql_debounce {
    uint32_t open_ms, close_ms; /**< required stable time: Ferrite 30 / 100 */
    uint8_t min_samples;        /**< at least this many agreeing readings (Ferrite 2) */
    bool state;                 /**< debounced result */
    bool last;                  /**< last raw reading */
    uint32_t stable_ms;
    uint8_t samples;
} bk4829_sql_debounce_t;
/**
 * Pure: initialise with Ferrite's 30 ms / 100 ms / 2 samples, closed.
 *
 * KB: docs/bk4829/features/squelch.md (Detecting squelch open)
 * Confidence: SINGLE
 * Conflict: C045
 */
void bk4829_sql_debounce_init(bk4829_sql_debounce_t *d);
/**
 * Pure: feed one raw reading taken dt_ms after the previous one; returns the debounced state.
 *
 * KB: docs/bk4829/features/squelch.md (Detecting squelch open)
 * Confidence: SINGLE
 * Conflict: C045
 */
bool bk4829_sql_debounce_update(bk4829_sql_debounce_t *d, bool raw_open, uint32_t dt_ms);

/**
 * Pure: REG_67 raw to dBm x 2 (raw - 320).
 *
 * KB: docs/bk4829/sequences/rx.md (6); docs/bk4819/features/rssi-noise-glitch.md
 * Confidence: DS
 * Conflict: C042
 */
int bk4829_rssi_to_dbm_x2(uint16_t raw);
/**
 * Pure: REG_67 raw to dBm, rounded toward minus infinity ((raw >> 1) - 160).
 *
 * KB: docs/bk4829/sequences/rx.md (6); docs/bk4819/features/rssi-noise-glitch.md
 * Confidence: DS
 * Conflict: C042
 */
int bk4829_rssi_to_dbm(uint16_t raw);
/**
 * Raw RSSI REG_67<8:0> (0.5 dB steps, offset -160 dBm).
 *
 * KB: docs/bk4829/sequences/rx.md (6); docs/bk4819/features/rssi-noise-glitch.md
 * Confidence: DS
 * Conflict: C042
 */
int bk4829_read_rssi_raw(bk4829_t *dev, uint16_t *raw);
/**
 * RSSI in dBm (rounded down).
 *
 * KB: docs/bk4829/sequences/rx.md (6); docs/bk4819/features/rssi-noise-glitch.md
 * Confidence: DS
 * Conflict: C042
 */
int bk4829_read_rssi_dbm(bk4829_t *dev, int16_t *dbm);
/**
 * Ex-noise REG_65<6:0>.
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS
 */
int bk4829_read_noise(bk4829_t *dev, uint8_t *noise);
/**
 * Glitch count REG_63<7:0> (about 10 ms window).
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS
 */
int bk4829_read_glitch(bk4829_t *dev, uint8_t *glitch);
/**
 * Raw REG_62 signal strength after the RX ADC, <14:8>, 1 dB/LSB.
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS
 */
int bk4829_read_adc_strength(bk4829_t *dev, uint8_t *val);
/**
 * Adjacent channel relative power REG_66: upper <14:8>, lower <6:0>.
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS
 */
int bk4829_read_adjacent_power(bk4829_t *dev, uint8_t *upper, uint8_t *lower);
/**
 * REG_6F AF input amplitude (dB), <7:0>.
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS
 */
int bk4829_read_af_amplitude(bk4829_t *dev, uint8_t *val);
/**
 * AF frequency counter REG_6E: 0.1 Hz units = Nout * 253906.25 / Rout, rounded (0 when Rout = 0).
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS
 */
int bk4829_read_af_freq_dhz(bk4829_t *dev, uint32_t *dhz);
/**
 * RSSI after a retune: waits settle_us, polls REG_63 until < 200 (at most 8 reads, 100 us
 * apart), discards one RSSI conversion, returns the next.
 *
 * KB: docs/bk4819/features/rssi-noise-glitch.md (Procedure); docs/bk4829/features/squelch.md
 * Confidence: SINGLE
 */
int bk4829_read_rssi_settled(bk4829_t *dev, uint32_t settle_us, uint16_t *raw);

/* ----------------------------------------------------------------------------------------
 * AGC, AFC
 * -------------------------------------------------------------------------------------- */
/**
 * Pure: gain table word from stage codes (lna_short 0..3, lna 0..7, mixer 0..3, pga 0..7).
 *
 * KB: docs/bk4819/features/agc.md (fields); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS
 * Conflict: C018 (vendor gain scale)
 */
uint16_t bk4829_agc_gain_word(uint8_t lna_short, uint8_t lna, uint8_t mixer, uint8_t pga);
/**
 * Pure: total attenuation in dB (<= 0) of a gain word, summing the vendor stage tables.
 *
 * KB: docs/bk4819/features/agc.md (fields); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS
 * Conflict: C018 (vendor gain scale)
 */
int bk4829_agc_word_db(uint16_t word);
/**
 * Pure: REG_49 word from thresholds (dB, high <13:7>, low <6:0>) and Lo selection (0..3).
 *
 * KB: docs/bk4819/features/agc.md (fields); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS
 * Conflict: C018 (vendor gain scale)
 */
uint16_t bk4829_agc_threshold_word(uint8_t high_db, uint8_t low_db, uint8_t lo_select);
/**
 * Pure: REG_7E index field for a fixed index -4..3 (0..3 as is, -1..-4 -> 7..4).
 *
 * KB: docs/bk4819/features/agc.md (fields); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS
 * Conflict: C018 (vendor gain scale)
 */
uint16_t bk4829_agc_fix_field(int8_t index);
/**
 * Write the BK4829 stock AGC tables (REG_10..14, REG_49 = 0x2AB2, REG_7B = 0x73DC).
 *
 * KB: docs/bk4829/diff-vs-bk4819.md (4, 5); docs/bk4829/sequences/init.md (2)
 * Confidence: MULTI
 */
int bk4829_agc_load_stock(bk4829_t *dev);
/**
 * Hardware AGC (REG_7E<15> = 0), other REG_7E bits kept.
 *
 * KB: docs/bk4819/features/agc.md (modes); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS (registers), MULTI (modes)
 */
int bk4829_agc_auto(bk4829_t *dev);
/**
 * Fixed gain index -4..3 (REG_7E<15> = 1, <14:12> = index). EINVAL out of range.
 *
 * KB: docs/bk4819/features/agc.md (modes); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS (registers), MULTI (modes)
 */
int bk4829_agc_fix(bk4829_t *dev, int8_t index);
/**
 * Manual RF gain: REG_13 = word and index 3 fixed.
 *
 * KB: docs/bk4819/features/agc.md (modes); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS (registers), MULTI (modes)
 */
int bk4829_set_manual_gain(bk4829_t *dev, uint16_t word);
/**
 * REG_7E DC filter bandwidths: tx <5:3>, rx <2:0> (0 = bypass).
 *
 * KB: docs/bk4819/features/agc.md (modes); docs/bk4829/diff-vs-bk4819.md (5)
 * Confidence: DS (registers), MULTI (modes)
 */
int bk4829_set_dc_filters(bk4829_t *dev, uint8_t tx, uint8_t rx);

/**
 * AFC: enable = REG_73<4> = 0; range 0 (widest) .. 7 (narrowest) in <13:11>.
 *
 * KB: docs/bk4819/features/afc.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS (REG_73), SINGLE (REG_6D scale)
 * Conflict: C033
 */
int bk4829_afc_set(bk4829_t *dev, bool enable, uint8_t range);
/**
 * Pure: REG_6D signed offset to Hz at 10/3 Hz per count (documented default).
 *
 * KB: docs/bk4819/features/afc.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS (REG_73), SINGLE (REG_6D scale)
 * Conflict: C033
 */
int32_t bk4829_afc_offset_hz(int16_t raw);
/**
 * Read REG_6D (signed).
 *
 * KB: docs/bk4819/features/afc.md; docs/bk4829/diff-vs-bk4819.md (10)
 * Confidence: DS (REG_73), SINGLE (REG_6D scale)
 * Conflict: C033
 */
int bk4829_afc_read_raw(bk4829_t *dev, int16_t *raw);

/* ----------------------------------------------------------------------------------------
 * Compander, noise gate, HPF1, emphasis
 * -------------------------------------------------------------------------------------- */
/**
 * REG_31<3> compander switch (RMW). Ratios have no documented BK4829 register.
 *
 * KB: docs/bk4829/features/compander.md
 * Confidence: DS
 */
int bk4829_set_compander(bk4829_t *dev, bool enable);
/**
 * RX AF noise gate: REG_28<8> enable, <7:0> level; REG_2A<13:8> release/attack codes 0..7
 * (0/6/12/24/48/96/192/384 ms). NOVEL for level/time constants.
 *
 * KB: docs/bk4829/features/compander.md; docs/bk4829/registers/REG_28.md, REG_2A.md, REG_2C.md,
 * REG_2F.md Confidence: NOVEL
 */
int bk4829_set_noise_gate(bk4829_t *dev, bool enable, uint8_t level, uint8_t release,
                          uint8_t attack);
/**
 * RX HPF1 (REG_28<11:9>) and TX HPF1 (REG_29<11:9>), 0 = bypass.
 *
 * KB: docs/bk4829/features/compander.md; docs/bk4829/registers/REG_28.md, REG_29.md
 * Confidence: DS
 */
int bk4829_set_hpf1(bk4829_t *dev, uint8_t rx_code, uint8_t tx_code);
/**
 * Pre-emphasis gain REG_2C<5:0> (24 = 0 dB, 34 = 10 dB), de-emphasis gain REG_2F<13:8>. NOVEL.
 *
 * KB: docs/bk4829/features/compander.md; docs/bk4829/registers/REG_28.md, REG_2A.md, REG_2C.md,
 * REG_2F.md Confidence: NOVEL
 */
int bk4829_set_emphasis_gain(bk4829_t *dev, uint8_t pre_code, uint8_t de_code);
/**
 * TX soft limiter REG_2F<7:5> factor, <4:0> threshold. NOVEL.
 *
 * KB: docs/bk4829/features/compander.md; docs/bk4829/registers/REG_28.md, REG_2A.md, REG_2C.md,
 * REG_2F.md Confidence: NOVEL
 */
int bk4829_set_soft_limiter(bk4829_t *dev, uint8_t factor, uint8_t threshold);

/* ----------------------------------------------------------------------------------------
 * Transmit
 * -------------------------------------------------------------------------------------- */
/**
 * Pure: REG_7D value for a mic gain (0..63) onto a base word (K1: 0xE900 | gain).
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4829/registers/REG_7D.md
 * Confidence: DS (fields), MULTI (stock words)
 * Conflict: C055, C066
 */
uint16_t bk4829_mic_word(uint16_t base, uint8_t gain);
/**
 * RMW REG_7D<5:0> mic sensitivity, 0.5 dB/step. EINVAL above 63.
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4829/registers/REG_7D.md
 * Confidence: DS (fields), MULTI (stock words)
 * Conflict: C055, C066
 */
int bk4829_set_mic_gain(bk4829_t *dev, uint8_t gain);
/**
 * REG_7D<6> ALC disable and REG_19<15> mic AGC disable (RMW).
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4829/registers/REG_7D.md
 * Confidence: DS (fields), MULTI (stock words)
 * Conflict: C055, C066
 */
int bk4829_set_alc(bk4829_t *dev, bool alc_enabled, bool mic_agc_enabled);
/**
 * RMW REG_40<11:0> deviation (0..0xFFF), upper nibble kept.
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4829/registers/REG_40.md
 * Confidence: MULTI
 * Conflict: C047
 */
int bk4829_set_tx_deviation(bk4829_t *dev, uint16_t dev12);
/**
 * REG_50 mute (0xBB18) / unmute (0x3B18).
 *
 * KB: docs/bk4829/sequences/tx.md (4)
 * Confidence: MULTI
 */
int bk4829_tx_audio_mute(bk4829_t *dev, bool mute);
/**
 * Pure: REG_36 word.
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4819/features/tx-power.md
 * Confidence: MULTI (gain split SINGLE below 280 MHz)
 */
uint16_t bk4829_pa_word(uint8_t bias, bool enable, uint8_t gain1, uint8_t gain2);
/**
 * Pure: stock gain byte for a frequency: 0x08 below 280 MHz, 0x22 at or above.
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4819/features/tx-power.md
 * Confidence: MULTI (gain split SINGLE below 280 MHz)
 */
uint8_t bk4829_pa_gain_for_hz(uint32_t hz);
/**
 * REG_36 = (bias << 8) | 0x80 | gain(hz).
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4819/features/tx-power.md
 * Confidence: MULTI (gain split SINGLE below 280 MHz)
 */
int bk4829_set_pa(bk4829_t *dev, uint8_t bias, uint32_t hz);
/**
 * REG_36 = 0x0022 (bias 0, disabled).
 *
 * KB: docs/bk4829/sequences/tx.md (4); docs/bk4819/features/tx-power.md
 * Confidence: MULTI (gain split SINGLE below 280 MHz)
 */
int bk4829_pa_off(bk4829_t *dev);
/**
 * Simple key-up (K1 BK4819_TxOn_Beep equivalent): REG_37, REG_52 = 0x028F, REG_30 = 0, 0xC1FE.
 *
 * KB: docs/bk4829/sequences/tx.md (2); docs/bk4829/sequences/set-frequency.md (tx_on)
 * Confidence: SINGLE
 */
int bk4829_tx_on(bk4829_t *dev);
/**
 * Voice key-up in RT-950 stock order (steps 1-10 of sequences/tx.md, PA word excluded):
 * REG_37, REG_30 = 0, 50 us, REG_47 keyed, frequency, REG_43, REG_50 unmute, REG_51/52 reset,
 * REG_7D = reg7d, scrambler off, deviation 0x50A, REG_30 (0 or 0x0200), 50 us, 0xC1FE.
 *
 * KB: docs/bk4829/sequences/tx.md (1)
 * Confidence: MULTI
 */
int bk4829_tx_key_up(bk4829_t *dev, uint32_t hz, bool narrow, uint16_t reg7d);
/**
 * Key-down.
 *
 * KB: docs/bk4829/sequences/tx.md (3)
 * Confidence: SINGLE
 */
int bk4829_tx_off(bk4829_t *dev, bk4829_tx_off_style_t style);

/* ----------------------------------------------------------------------------------------
 * Sub-tones: CTCSS, DCS, tails, scan
 * -------------------------------------------------------------------------------------- */
/**
 * Pure: CTC1 word for a tone in 0.1 Hz, round(f_Hz x 20.64888) (REG_07<12:0>, mode 0).
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/sequences/ctcss.md (1, 2)
 * Confidence: MULTI (words), SINGLE (Ferrite RX/tails)
 * Conflict: C016 (462 detect, 0x0471 TX), C015
 */
uint16_t bk4829_ctc1_word(uint16_t dhz);
/**
 * Pure: CTC2/CTC3 tail word, round(25391 / f_Hz), below 100 Hz.
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/sequences/ctcss.md (1, 2)
 * Confidence: MULTI (words), SINGLE (Ferrite RX/tails)
 * Conflict: C016 (462 detect, 0x0471 TX), C015
 */
uint16_t bk4829_ctc2_word(uint16_t dhz);
/**
 * Pure: DCS 23-bit codeword of a code given as an octal number written in decimal digits
 * (023 -> 23). Returns 0 when a digit is 8 or 9 or the value exceeds 777.
 *
 * KB: docs/bk4819/features/cdcss.md (Code word construction); docs/bk4829/features/ctcss.md
 * Confidence: MULTI
 */
uint32_t bk4829_dcs_word(uint16_t code_octal);
/**
 * Pure: true for the 104 standard DCS codes.
 *
 * KB: docs/bk4819/features/cdcss.md (Code word construction); docs/bk4829/features/ctcss.md
 * Confidence: MULTI
 */
bool bk4829_dcs_code_is_standard(uint16_t code_octal);
/**
 * Pure: nearest standard CTCSS tone (0.1 Hz units) to a measured value.
 *
 * KB: docs/bk4819/features/ctcss.md (standard tone table)
 * Confidence: MULTI
 */
uint16_t bk4829_ctcss_nearest_dhz(uint16_t dhz);
/**
 * Pure: REG_68 count to 0.1 Hz at scale counts/Hz x 1000 (BK4829_CTCSS_SCAN_SCALE_*). CONFLICT
 * C049.
 *
 * KB: docs/bk4829/features/ctcss.md (scan); docs/bk4829/sequences/ctcss.md (4)
 * Confidence: DS (registers), CONFLICT (scale)
 * Conflict: C049
 */
uint16_t bk4829_ctcss_scan_to_dhz(uint16_t count, uint32_t scale_x1000);

/**
 * CTCSS receive: REG_51 = 0x1000 | gain, REG_07 = ctc1 word, REG_52 = 0x0292 (Ferrite).
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/sequences/ctcss.md (1, 2)
 * Confidence: MULTI (words), SINGLE (Ferrite RX/tails)
 * Conflict: C016 (462 detect, 0x0471 TX), C015
 */
int bk4829_ctcss_rx(bk4829_t *dev, uint16_t dhz, uint8_t gain);
/**
 * CTCSS transmit (and receive): REG_51 = 0x9000 | gain, REG_07.
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/sequences/ctcss.md (1, 2)
 * Confidence: MULTI (words), SINGLE (Ferrite RX/tails)
 * Conflict: C016 (462 detect, 0x0471 TX), C015
 */
int bk4829_ctcss_tx(bk4829_t *dev, uint16_t dhz, uint8_t gain);
/**
 * REG_07 = 0x2000 | ctc2 word of 55 Hz (462): tail detect.
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/sequences/ctcss.md (1, 2)
 * Confidence: MULTI (words), SINGLE (Ferrite RX/tails)
 * Conflict: C016 (462 detect, 0x0471 TX), C015
 */
int bk4829_tail_detect(bk4829_t *dev);
/**
 * Tail generation at unkey. gain applies to REG_51.
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/sequences/ctcss.md (1, 2)
 * Confidence: MULTI (words), SINGLE (Ferrite RX/tails)
 * Conflict: C016 (462 detect, 0x0471 TX), C015
 */
int bk4829_tail_tx(bk4829_t *dev, bk4829_tail_t kind, uint8_t gain);
/**
 * DCS on RX and TX. inverted selects REG_51<13> = 0 (the chip complements the word, C048);
 * REG_51 = 0x8000 | (normal ? 0x2000 : 0) | gain, REG_07 = 0x0AD7, REG_08 = low, high.
 *
 * KB: docs/bk4829/features/ctcss.md (REG_51 values, Polarity bit); docs/bk4829/sequences/ctcss.md
 * (3) Confidence: MULTI Conflict: C048
 */
int bk4829_dcs_set(bk4829_t *dev, uint16_t code_octal, bool inverted, uint8_t gain);
/**
 * Sub-tone off: REG_51 = 0.
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/registers/REG_0C.md, REG_51.md
 * Confidence: DS
 */
int bk4829_subtone_off(bk4829_t *dev);
/**
 * REG_0C detect flags (raw).
 *
 * KB: docs/bk4829/features/ctcss.md; docs/bk4829/registers/REG_0C.md, REG_51.md
 * Confidence: DS
 */
int bk4829_read_status(bk4829_t *dev, uint16_t *status);

typedef enum { BK4829_SCAN_NONE, BK4829_SCAN_CTCSS, BK4829_SCAN_DCS } bk4829_scan_kind_t;
typedef struct bk4829_subtone_result {
    bk4829_scan_kind_t kind;
    uint16_t ctcss_dhz; /**< raw scaled value, not snapped */
    uint32_t dcs_word;  /**< 23-bit word as received (not frame aligned) */
} bk4829_subtone_result_t;
/**
 * Sub-tone scan setup: REG_51 = gain (CDCSS mode, auto bandwidths), REG_07 = 0x0AD7.
 *
 * KB: docs/bk4829/features/ctcss.md (scan); docs/bk4829/sequences/ctcss.md (4)
 * Confidence: DS (registers), CONFLICT (scale)
 * Conflict: C049
 */
int bk4829_subtone_scan_start(bk4829_t *dev, uint8_t gain);
/**
 * Read REG_68, REG_69 and REG_6A (the latter only when REG_69<15> = 0).
 *
 * KB: docs/bk4829/features/ctcss.md (scan); docs/bk4829/sequences/ctcss.md (4)
 * Confidence: DS (registers), CONFLICT (scale)
 * Conflict: C049
 */
int bk4829_subtone_scan_read(bk4829_t *dev, uint32_t scale_x1000, bk4829_subtone_result_t *out);

/* ----------------------------------------------------------------------------------------
 * Tones, DTMF, beep, scrambler
 * -------------------------------------------------------------------------------------- */
/**
 * Pure: tone word, round(f_Hz x 10.32444) (REG_71/72).
 *
 * KB: docs/bk4829/features/tone-generator.md; docs/bk4829/sequences/tx.md (5)
 * Confidence: DS (formulas), MULTI/SINGLE (gains)
 * Conflict: C039
 */
uint16_t bk4829_tone_word(uint32_t hz);
/**
 * Pure: same for 0.1 Hz units.
 *
 * KB: docs/bk4829/features/tone-generator.md; docs/bk4829/sequences/tx.md (5)
 * Confidence: DS (formulas), MULTI/SINGLE (gains)
 * Conflict: C039
 */
uint16_t bk4829_tone_word_dhz(uint32_t dhz);
/**
 * Pure: REG_70 value for two tones.
 *
 * KB: docs/bk4829/features/tone-generator.md; docs/bk4829/sequences/tx.md (5)
 * Confidence: DS (formulas), MULTI/SINGLE (gains)
 * Conflict: C039
 */
uint16_t bk4829_tone_gain_word(bool en1, uint8_t gain1, bool en2, uint8_t gain2);
/**
 * Pure: DTMF row/column frequencies for a symbol code 0..15 in the order "0123456789ABCD*#".
 * Returns false for an invalid code.
 *
 * KB: docs/bk4819/features/dtmf.md (TX tone pairs); docs/bk4829/features/tone-generator.md (DTMF)
 * Confidence: MULTI
 */
bool bk4829_dtmf_freqs(uint8_t code, uint16_t *row_hz, uint16_t *col_hz);
/**
 * Pure: symbol character to code (0..15), -1 if invalid.
 *
 * KB: docs/bk4819/features/dtmf.md (TX tone pairs); docs/bk4829/features/tone-generator.md (DTMF)
 * Confidence: MULTI
 */
int bk4829_dtmf_code(char symbol);
/**
 * Two tones (REG_71, REG_72, REG_70). Gains 0..127.
 *
 * KB: docs/bk4829/features/tone-generator.md; docs/bk4829/sequences/tx.md (5)
 * Confidence: DS (formulas), MULTI/SINGLE (gains)
 * Conflict: C039
 */
int bk4829_tones_set(bk4829_t *dev, uint16_t f1_hz, uint8_t g1, uint16_t f2_hz, uint8_t g2);
/**
 * Single tone: REG_71 = word, REG_72 = 0, REG_70 = 0x8000 | gain << 8 (stock gain 0x17).
 *
 * KB: docs/bk4829/features/tone-generator.md; docs/bk4829/sequences/tx.md (5)
 * Confidence: DS (formulas), MULTI/SINGLE (gains)
 * Conflict: C039
 */
int bk4829_tone_tx(bk4829_t *dev, uint16_t hz, uint8_t gain);
/**
 * REG_70 = 0 (generator, DTMF detector and FSK gain all share it).
 *
 * KB: docs/bk4829/features/tone-generator.md; docs/bk4829/sequences/tx.md (5)
 * Confidence: DS (formulas), MULTI/SINGLE (gains)
 * Conflict: C039
 */
int bk4829_tones_off(bk4829_t *dev);
/**
 * DTMF digit pair at stock gains 0x45 (REG_70 = 0xC5C5).
 *
 * KB: docs/bk4819/features/dtmf.md (TX tone pairs); docs/bk4829/features/tone-generator.md (DTMF)
 * Confidence: MULTI
 */
int bk4829_dtmf_tx_symbol(bk4829_t *dev, uint8_t code);
/**
 * Voice to tone transmit (RT-950 order): REG_30 = 0x0200 (wide) / 0, 50 us, tones,
 * REG_40 = 0x43C, REG_47 = 0x6042, REG_30 = 0xC3FA.
 *
 * KB: docs/bk4829/sequences/tx.md (5)
 * Confidence: MULTI
 */
int bk4829_tx_switch_to_tones(bk4829_t *dev, bool wide, uint16_t f1_hz, uint16_t f2_hz,
                              uint8_t gain);
/**
 * Tone back to voice: REG_30 DAC only, REG_70 = 0, deviation 0x50A, REG_47 keyed, REG_30 voice.
 *
 * KB: docs/bk4829/sequences/tx.md (5)
 * Confidence: MULTI
 */
int bk4829_tx_switch_to_voice(bk4829_t *dev, bool wide);
/**
 * Local beep (K10 Pro stock): REG_30 = 0, 0x0302, REG_47 route 3, REG_70 = 0xE000, REG_71.
 * The vendor text also asks for REG_03<9> = 1; stock firmware does not write it.
 *
 * KB: docs/bk4829/sequences/tx.md (6)
 * Confidence: SINGLE
 */
int bk4829_beep_on(bk4829_t *dev, uint16_t hz);
/**
 * Beep off: REG_70 = 0, REG_47 route 0.
 *
 * KB: docs/bk4829/sequences/tx.md (6)
 * Confidence: SINGLE
 */
int bk4829_beep_off(bk4829_t *dev);

/**
 * DTMF detector: sixteen REG_09 writes, (index << 12) | coefficient.
 *
 * KB: docs/bk4819/features/dtmf.md (RX procedure); docs/bk4829/sequences/rx.md (8)
 * Confidence: MULTI (coefficients), SINGLE (K1/Ferrite REG_24)
 * Conflict: C041
 */
int bk4829_dtmf_load_coefficients(bk4829_t *dev);
/**
 * Pure: REG_24 word: bit 15, threshold <14:7>, bit 6, enable <5>, mode <4> (1 = DTMF), symbols
 * <3:0>.
 *
 * KB: docs/bk4819/features/dtmf.md (RX procedure); docs/bk4829/sequences/rx.md (8)
 * Confidence: MULTI (coefficients), SINGLE (K1/Ferrite REG_24)
 * Conflict: C041
 */
uint16_t bk4829_reg24_word(uint8_t threshold, bool dtmf_mode, uint8_t symbols);
/**
 * Enable detection: REG_21 = 0x06D8, REG_24 = word, REG_70 = 0xC5C5, REG_3F |= bit 11.
 *
 * KB: docs/bk4819/features/dtmf.md (RX procedure); docs/bk4829/sequences/rx.md (8)
 * Confidence: MULTI (coefficients), SINGLE (K1/Ferrite REG_24)
 * Conflict: C041
 */
int bk4829_dtmf_rx_enable(bk4829_t *dev, uint16_t reg24);
/**
 * Disable: REG_70 = 0, REG_24 bit 5 cleared, REG_3F bit 11 cleared.
 *
 * KB: docs/bk4819/features/dtmf.md (RX procedure); docs/bk4829/sequences/rx.md (8)
 * Confidence: MULTI (coefficients), SINGLE (K1/Ferrite REG_24)
 * Conflict: C041
 */
int bk4829_dtmf_rx_disable(bk4829_t *dev);
/**
 * Received symbol code REG_0B<11:8> (use bk4829_dtmf_char for the character).
 *
 * KB: docs/bk4819/features/dtmf.md (RX procedure); docs/bk4829/sequences/rx.md (8)
 * Confidence: MULTI (coefficients), SINGLE (K1/Ferrite REG_24)
 * Conflict: C041
 */
int bk4829_dtmf_read_code(bk4829_t *dev, uint8_t *code);
/**
 * Pure: character for a code, '?' when invalid.
 *
 * KB: docs/bk4819/features/dtmf.md (TX tone pairs); docs/bk4829/features/tone-generator.md (DTMF)
 * Confidence: MULTI
 */
char bk4829_dtmf_char(uint8_t code);
/**
 * SelCall detection (REG_21 = 0x06FD, REG_24 mode 0). NOVEL: single stock source for REG_21.
 *
 * KB: docs/bk4819/registers/REG_24.md; docs/bk4829/registers/REG_24.md, REG_21.md
 * Confidence: NOVEL
 */
int bk4829_selcall_rx_enable(bk4829_t *dev, uint8_t threshold, uint8_t max_symbols);

/**
 * Pure: REG_71 word for a scrambler inversion frequency 2600..3500 Hz, 0 when out of range.
 *
 * KB: docs/bk4819/features/scrambler.md; docs/bk4829/diff-vs-bk4819.md (12)
 * Confidence: MULTI
 */
uint16_t bk4829_scrambler_word(uint16_t hz);
/**
 * Scrambler on/off (REG_31<1> RMW) and frequency (REG_71, shared with tone 1).
 *
 * KB: docs/bk4819/features/scrambler.md; docs/bk4829/diff-vs-bk4819.md (12)
 * Confidence: MULTI
 */
int bk4829_set_scrambler(bk4829_t *dev, bool enable, uint16_t hz);

/* ----------------------------------------------------------------------------------------
 * FSK modem
 * -------------------------------------------------------------------------------------- */
typedef struct bk4829_fsk_cfg {
    uint8_t tx_mode;       /**< REG_58<15:13>: 0 FSK, 1 FFSK 1200/1800, 3 FFSK 1200/2400, 5 SAME */
    uint8_t rx_mode;       /**< REG_58<12:10>: 0 FSK/SAME, 7 FFSK 1200/1800, 4 FFSK 1200/2400 */
    uint8_t rx_gain;       /**< REG_58<9:8> (Ferrite uses 0) */
    uint8_t preamble_type; /**< REG_58<5:4>: 3 = 0xAA, 2 = 0x55, 0 = from sync byte 0 */
    uint8_t rx_bw;         /**< REG_58<3:1>: 4 FSK 2.4K, 0 FSK 1.2K, 1 FFSK 1200/1800, 2 SAME */
    uint16_t baud;         /**< bit rate for REG_72 (1200, 2400...) */
    uint8_t tone2_gain;    /**< REG_70<6:0>; tone 2 enable (bit 7) is set */
    uint8_t sync[4];       /**< sync bytes, byte 0 first on air */
    bool sync4;            /**< 4 sync bytes instead of 2 */
    uint8_t preamble_len;  /**< 1..16 bytes */
    bool crc;              /**< hardware CRC (REG_5C<6>); POCSAG needs it off */
    bool scramble;         /**< REG_59<13> hardware scrambler: keep off for non-BK partners */
    bool invert_rx, invert_tx;
    uint16_t length;  /**< frame length in bytes, 1..2048 (REG_5D = length - 1) */
    int32_t fifo_thr; /**< REG_5E word, or -1 to leave it */
} bk4829_fsk_cfg_t;

/**
 * Pure: REG_72 baud word, round(baud x 10.32444) (1200 -> 0x3065, 2400 -> 0x60CB).
 *
 * KB: docs/bk4829/features/fsk.md; docs/bk4829/sequences/fsk.md (derivations)
 * Confidence: DS (fields), MULTI (known-good words)
 */
uint16_t bk4829_fsk_baud_word(uint16_t baud);
/**
 * Pure: REG_5D word for a length in bytes (1..2048; 0xFFFF when out of range, 1 byte gives 0x0000).
 *
 * KB: docs/bk4829/features/fsk.md; docs/bk4829/sequences/fsk.md (derivations)
 * Confidence: DS (fields), MULTI (known-good words)
 */
uint16_t bk4829_fsk_length_word(uint16_t bytes);
/**
 * Pure: REG_58 word.
 *
 * KB: docs/bk4829/features/fsk.md; docs/bk4829/sequences/fsk.md (derivations)
 * Confidence: DS (fields), MULTI (known-good words)
 */
uint16_t bk4829_fsk_mode_word(const bk4829_fsk_cfg_t *cfg, bool enable);
/**
 * Pure: REG_59 base word (scramble, inverts, preamble length - 1, sync length), no action bits.
 *
 * KB: docs/bk4829/features/fsk.md; docs/bk4829/sequences/fsk.md (derivations)
 * Confidence: DS (fields), MULTI (known-good words)
 */
uint16_t bk4829_fsk_ctrl_word(const bk4829_fsk_cfg_t *cfg);
/**
 * Pure: FIFO word to the two bytes in on-air order (low half first, BK4829 order).
 *
 * KB: docs/bk4829/features/fsk.md (Behaviour facts: byte order)
 * Confidence: MULTI
 */
void bk4829_fsk_word_to_bytes(uint16_t word, uint8_t out[2]);

/**
 * Modem off: REG_3F = 0, REG_59 = 0, REG_58 = 0, REG_02 = 0 (this also ends a frame).
 *
 * KB: docs/bk4829/sequences/fsk.md (1, 2); docs/bk4829/features/fsk.md
 * Confidence: SINGLE
 */
int bk4829_fsk_off(bk4829_t *dev);
/**
 * Program the modem registers (REG_58 with enable, 70, 72, 5A, 5B, 5C, 5D, optional 5E).
 *
 * KB: docs/bk4829/sequences/fsk.md (1, 2); docs/bk4829/features/fsk.md
 * Confidence: SINGLE
 */
int bk4829_fsk_configure(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg);
/**
 * Arm receive: configure, REG_59 base, clear RX FIFO, RX enable, REG_02 = 0, REG_3F |= 0x3002.
 *
 * KB: docs/bk4829/sequences/fsk.md (1, 2); docs/bk4829/features/fsk.md
 * Confidence: SINGLE
 */
int bk4829_fsk_rx_arm(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg);
/**
 * Clear the RX FIFO and re-enable receive (REG_59 with bit 14, then with bit 12).
 *
 * KB: docs/bk4829/sequences/fsk.md (1, 2); docs/bk4829/features/fsk.md
 * Confidence: SINGLE
 */
int bk4829_fsk_rx_clear(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg);
/**
 * Read one FIFO word (REG_5F).
 *
 * KB: docs/bk4829/features/fsk.md (Behaviour facts: byte order)
 * Confidence: MULTI
 */
int bk4829_fsk_read_word(bk4829_t *dev, uint16_t *word);
/**
 * Read one FIFO word and split it in on-air order.
 *
 * KB: docs/bk4829/features/fsk.md (Behaviour facts: byte order)
 * Confidence: MULTI
 */
int bk4829_fsk_read_bytes(bk4829_t *dev, uint8_t out[2]);
/**
 * Sync flags REG_0B: bit 6/7 sync positive/negative, bit 4 CRC pass.
 *
 * KB: docs/bk4829/sequences/fsk.md (1, 2); docs/bk4829/features/fsk.md
 * Confidence: SINGLE
 */
int bk4829_fsk_status(bk4829_t *dev, uint16_t *reg0b);
/**
 * TX configuration refusing unsupported rates: BK48XX_EINVAL when baud > 1200 or tx_mode 3
 * (2400 TX is unresolved, conflicts.md C040). Transmitter must already be keyed in tone mode
 * (REG_30 = 0xC3FA).
 *
 * KB: docs/bk4829/sequences/fsk.md (3); docs/bk4829/features/fsk.md (Procedure: send a packet)
 * Confidence: MULTI (AirCopy), SINGLE (Ferrite)
 * Conflict: C040
 */
int bk4829_fsk_tx_configure(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg);
/**
 * Send n words (16-bit FIFO words written verbatim; TX byte order is undocumented): REG_3F TX
 * done enabled, clear TX FIFO, load, wait 20 ms, TX enable (the scrambler bit REG_59<13>, when
 * cfg->scramble, is set only on this write), poll REG_0C<0> every 5 ms up to
 * timeout_ms (BK48XX_ETIMEOUT), then bk4829_fsk_tx_end. The 128-word FIFO limit is enforced
 * (BK48XX_EINVAL). The caller must have run bk4829_fsk_tx_configure with length = 2n.
 *
 * KB: docs/bk4829/sequences/fsk.md (3); docs/bk4829/features/fsk.md (Procedure: send a packet)
 * Confidence: MULTI (AirCopy), SINGLE (Ferrite)
 * Conflict: C040
 */
int bk4829_fsk_send(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg, const uint16_t *words, size_t n,
                    uint32_t timeout_ms);
/**
 * End of TX: REG_02 = 0, REG_3F FSK bits cleared, REG_59 base, modem TX off.
 *
 * KB: docs/bk4829/sequences/fsk.md (3); docs/bk4829/features/fsk.md (Procedure: send a packet)
 * Confidence: MULTI (AirCopy), SINGLE (Ferrite)
 * Conflict: C040
 */
int bk4829_fsk_tx_end(bk4829_t *dev, const bk4829_fsk_cfg_t *cfg);

/**
 * POCSAG 1200 receive profile (K1 field-measured): sync 0x7CD215D8, 16 preamble bytes, CRC off,
 * 2040 byte frame, REG_70 = 0x00C3 gain.
 *
 * KB: docs/bk4829/sequences/fsk.md (1, 2); docs/bk4829/features/fsk.md
 * Confidence: SINGLE
 */
void bk4829_fsk_cfg_pocsag(bk4829_fsk_cfg_t *cfg, uint16_t baud);
/**
 * AirCopy-style 1200 baud FSK data profile (CRC on, REG_5E = 0x3204).
 *
 * KB: docs/bk4829/sequences/fsk.md (3); docs/bk4829/features/fsk.md (Procedure: send a packet)
 * Confidence: MULTI (AirCopy), SINGLE (Ferrite)
 * Conflict: C040
 */
void bk4829_fsk_cfg_aircopy(bk4829_fsk_cfg_t *cfg, uint16_t length);

/* ----------------------------------------------------------------------------------------
 * Interrupts, GPIO, VOX, scans
 * -------------------------------------------------------------------------------------- */
/**
 * REG_3F = mask (BK4829_IRQ_* bits).
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md; docs/bk4829/sequences/rx.md (6)
 * Confidence: DS (bits), MULTI (procedure)
 * Conflict: C014
 */
int bk4829_irq_set_mask(bk4829_t *dev, uint16_t mask);
/**
 * REG_3F RMW: set the bits in `set`, clear the bits in `clear`.
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md; docs/bk4829/sequences/rx.md (6)
 * Confidence: DS (bits), MULTI (procedure)
 * Conflict: C014
 */
int bk4829_irq_update_mask(bk4829_t *dev, uint16_t set, uint16_t clear);
/**
 * Read REG_0C; if bit 0 is set write REG_02 = 0 then read REG_02 into *flags, else *flags = 0.
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md; docs/bk4829/sequences/rx.md (6)
 * Confidence: DS (bits), MULTI (procedure)
 * Conflict: C014
 */
int bk4829_irq_poll(bk4829_t *dev, uint16_t *flags);
/**
 * Discard stale flags: REG_02 = 0.
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md; docs/bk4829/sequences/rx.md (6)
 * Confidence: DS (bits), MULTI (procedure)
 * Conflict: C014
 */
int bk4829_irq_clear(bk4829_t *dev);

/**
 * GPIO output: pin 0..6 is the register bit position (pin 0 = package pin 2 ... pin 6 =
 * package pin 28, conflicts.md C010). Enables the output and sets the level.
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md (GPIO)
 * Confidence: DS
 * Conflict: C010
 */
int bk4829_gpio_write(bk4829_t *dev, uint8_t pin, bool level);
/**
 * Disable the output of a pin (high-Z / input).
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md (GPIO)
 * Confidence: DS
 * Conflict: C010
 */
int bk4829_gpio_release(bk4829_t *dev, uint8_t pin);
/**
 * Input level of a pin (REG_0A), the output is disabled first.
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md (GPIO)
 * Confidence: DS
 * Conflict: C010
 */
int bk4829_gpio_read(bk4829_t *dev, uint8_t pin, bool *level);
/**
 * Route an internal signal to a pin: type 0 level, 1 interrupt, 2 squelch, 3 VOX, 4-6
 * CTCSS/CDCSS results, 7 tail, 8 DTMF flag, 9 sub-tone wave (REG_34 / REG_35 nibble).
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md (GPIO)
 * Confidence: DS
 * Conflict: C010
 */
int bk4829_gpio_set_function(bk4829_t *dev, uint8_t pin, uint8_t type);
/**
 * Raw REG_33 for board setup (K1 stock 0x9000, K10 Pro 0x8000 after REG_3F = 0).
 *
 * KB: docs/bk4819/features/interrupts-and-gpio.md (GPIO)
 * Confidence: DS
 * Conflict: C010
 */
int bk4829_gpio_write_raw(bk4829_t *dev, uint16_t reg33);

/**
 * VOX thresholds and timing: REG_46<10:0> on, REG_79<10:0> off, REG_79<15:11> interval,
 * REG_7A<15:12> delay (x ~128 ms). Stock: interval 3, delay 2.
 *
 * KB: docs/bk4819/features/vox.md; docs/bk4829/diff-vs-bk4819.md (14)
 * Confidence: DS (registers), MULTI (K5 constants)
 * Conflict: C036
 */
int bk4829_vox_config(bk4829_t *dev, uint16_t on_thr, uint16_t off_thr, uint8_t interval,
                      uint8_t delay);
/**
 * REG_31<2> VOX detection enable (RMW).
 *
 * KB: docs/bk4819/features/vox.md; docs/bk4829/diff-vs-bk4819.md (14)
 * Confidence: DS (registers), MULTI (K5 constants)
 * Conflict: C036
 */
int bk4829_vox_enable(bk4829_t *dev, bool enable);
/**
 * REG_64 voice amplitude (16 bit).
 *
 * KB: docs/bk4819/features/vox.md; docs/bk4829/diff-vs-bk4819.md (14)
 * Confidence: DS (registers), MULTI (K5 constants)
 * Conflict: C036
 */
int bk4829_vox_amplitude(bk4829_t *dev, uint16_t *amp);
/**
 * REG_0C<2>.
 *
 * KB: docs/bk4819/features/vox.md; docs/bk4829/diff-vs-bk4819.md (14)
 * Confidence: DS (registers), MULTI (K5 constants)
 * Conflict: C036
 */
int bk4829_vox_active(bk4829_t *dev, bool *active);

/**
 * Hardware frequency counter: REG_32 = (time << 14) | 0x0245; time 0..3 = 0.2/0.4/0.8/1.6 s.
 * Input above about -40 dBm needed.
 *
 * KB: docs/bk4829/sequences/rx.md (7); docs/bk4819/features/spectrum-scan.md (Hardware frequency
 * scan) Confidence: DS (result), MULTI (words)
 */
int bk4829_freq_scan_start(bk4829_t *dev, uint8_t time);
/**
 * Stop: REG_32 = (time << 14) | 0x0244.
 *
 * KB: docs/bk4829/sequences/rx.md (7); docs/bk4819/features/spectrum-scan.md (Hardware frequency
 * scan) Confidence: DS (result), MULTI (words)
 */
int bk4829_freq_scan_stop(bk4829_t *dev, uint8_t time);
/**
 * Returns 1 while busy, 0 with *hz set when finished, negative on error.
 *
 * KB: docs/bk4829/sequences/rx.md (7); docs/bk4819/features/spectrum-scan.md (Hardware frequency
 * scan) Confidence: DS (result), MULTI (words)
 */
int bk4829_freq_scan_read(bk4829_t *dev, uint32_t *hz);
/**
 * One RSSI sweep point: retune (RT-950 style, AF DAC kept) then bk4829_read_rssi_settled.
 *
 * KB: docs/bk4819/features/spectrum-scan.md (RSSI sweep); docs/bk4829/sequences/set-frequency.md
 * (RT-950 tune) Confidence: SINGLE
 */
int bk4829_sweep_point(bk4829_t *dev, uint32_t hz, uint32_t settle_us, uint16_t *raw);

#ifdef __cplusplus
}
#endif

#endif /* BK4829_H */
