/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/*
 * Golden vectors for the BK4819 driver (generated table: golden/bk4819_golden.h).
 *
 * dispatch() maps each vector op to driver calls. Variant ops (hawk5 / s0v4 ladder, egzumer,
 * OneOfEleven, nicFW bandwidth words, other firmwares' deviation scalings) are composed from
 * the driver's pure helpers using the field values published in the KB tables
 * (docs/bk4819/features/filters-bandwidth.md, sequences/tx.md). Vectors the driver deliberately
 * does not reproduce are listed in divergences[] with the reason; they are never skipped silently.
 */
#include <stdio.h>
#include <string.h>

#include "bk4819.h"
#include "bk4819_golden.h"
#include "golden_runner.h"

#define IS(s) (strcmp(op, (s)) == 0)
#define NEED(call)                                                                                 \
    do {                                                                                           \
        if ((call) != 0) {                                                                         \
            return GV_RC_BAD_ARGS;                                                                 \
        }                                                                                          \
    } while (0)
/* Driver call whose result is not compared: a nonzero status fails the vector. */
#define DO(call) return (call) == 0 ? 0 : GV_RC_BAD_ARGS

/* Octal digits as written in the vector ("023") to the decimal-digit number the API takes. */
static int octal_digits(const char *s, uint16_t *out) {
    unsigned v = 0;
    size_t i;
    if (s == NULL || s[0] == '\0') {
        return -1;
    }
    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return -1;
        }
        v = v * 10u + (unsigned)(s[i] - '0');
    }
    *out = (uint16_t)v;
    return 0;
}

/* KB filters-bandwidth.md: hawk5 / s0v4 ladder arrays, indexed by 9 - UI index. */
static const uint8_t lad_rf[10] = {7, 5, 4, 3, 2, 1, 3, 1, 1, 0};
static const uint8_t lad_af[10] = {4, 5, 6, 7, 0, 0, 3, 0, 2, 1};
static const uint8_t lad_bs[10] = {2, 2, 2, 2, 2, 2, 0, 0, 1, 1};
static const uint8_t lad_weak[10] = {6, 4, 3, 2, 2, 1, 2, 1, 0, 0};
static const unsigned lad_khz[10] = {6, 7, 9, 10, 12, 14, 17, 20, 23, 26};

static int ladder_index(long long khz) {
    int i;
    for (i = 0; i < 10; i++) {
        if (lad_khz[i] == (unsigned)khz) {
            return 9 - i;
        }
    }
    return -1;
}

static int dispatch(const gv_vector_t *v, mock_t *m) {
    const char *op = v->op;
    bk4819_t dev;
    long long a = 0, b = 0, c = 0;
    const char *s = NULL;

    (void)bk4819_ctx_init(&dev, &m->hal);

    /* ---- lifecycle -------------------------------------------------------------------- */
    if (IS("reset")) {
        DO(bk4819_reset(&dev));
    }
    if (IS("init")) {
        bk4819_init_profile_t p = BK4819_INIT_K5;
        if (strstr(v->name, "beken") != NULL) {
            p = BK4819_INIT_BEKEN;
        } else if (strstr(v->name, "nicfw") != NULL) {
            p = BK4819_INIT_NICFW;
        } else if (strstr(v->name, "rt470x") != NULL) {
            p = BK4819_INIT_RT470X;
        }
        DO(bk4819_init_profile(&dev, p));
    }
    if (IS("probe_id")) {
        bool ok = false;
        NEED(bk4819_probe_id(&dev, &ok));
        return ok ? 1 : 0;
    }
    if (IS("idle")) {
        DO(bk4819_idle(&dev));
    }
    if (IS("sleep")) {
        DO(bk4819_sleep(&dev));
    }
    if (IS("wake")) {
        DO(bk4819_wake(&dev));
    }
    if (IS("rx_on") || IS("rx_turn_on")) {
        DO(bk4819_rx_on(&dev));
    }
    if (IS("rx_turn_on_af_dac_first")) {
        DO(bk4819_rx_on_af_dac_first(&dev));
    }
    if (IS("tx_on")) {
        DO(bk4819_tx_on(&dev));
    }
    if (IS("tx_enable_mic")) {
        DO(bk4819_tx_on_af_dac_first(&dev)); /* RT-890 OEFW: REG_30 = 0x0200 before 0xC1FE */
    }
    if (IS("enable_tx_link")) {
        DO(bk4819_enable_tx_link(&dev));
    }
    if (IS("prepare_transmit")) {
        DO(bk4819_prepare_transmit(&dev));
    }
    if (IS("turn_off_tones_turn_on_rx")) {
        DO(bk4819_turn_off_tones_turn_on_rx(&dev));
    }
    if (IS("enter_tx_mute") || IS("exit_tx_mute") || IS("tx_audio_mute")) {
        bool mute = IS("enter_tx_mute");
        if (IS("tx_audio_mute")) {
            NEED(gv_arg_int(v, "mute", &a));
            mute = a != 0;
        }
        DO(bk4819_tx_audio_mute(&dev, mute));
    }

    /* ---- frequency / crystal ---------------------------------------------------------- */
    if (IS("set_frequency")) {
        NEED(gv_arg_int(v, "hz", &a));
        DO(bk4819_set_frequency(&dev, (uint32_t)a));
    }
    if (IS("tune_rx")) {
        NEED(gv_arg_int(v, "hz", &a));
        DO(bk4819_tune_rx(&dev, (uint32_t)a));
    }
    if (IS("retune_vco_toggle")) {
        NEED(gv_arg_int(v, "hz", &a));
        DO(bk4819_retune_vco_toggle(&dev, (uint32_t)a));
    }
    if (IS("set_frequency_retrigger")) {
        NEED(gv_arg_int(v, "hz", &a));
        DO(bk4819_set_frequency_retrigger(&dev, (uint32_t)a));
    }
    if (IS("set_crystal_trim")) {
        NEED(gv_arg_int(v, "trim_steps", &a));
        DO(bk4819_set_crystal_trim(&dev, (int16_t)a));
    }

    /* ---- filters, modulation, routes -------------------------------------------------- */
    if (IS("set_filter_bandwidth")) {
        NEED(gv_arg_str(v, "bandwidth", &s));
        DO(bk4819_set_filter_bandwidth(&dev, strcmp(s, "narrow") == 0 ? BK4819_BW_NARROW
                                                                      : BK4819_BW_WIDE));
    }
    if (IS("set_filter_bandwidth_1o11")) {
        /* KB table: wide rf4 weak2 lpf4 mode2; narrow 4/2/6/0; narrower 3/2/1/1 */
        NEED(gv_arg_str(v, "bandwidth", &s));
        if (strcmp(s, "wide") == 0) {
            DO(bk4819_set_filter_word(&dev, bk4819_reg43_word(4, 2, 4, 2, false)));
        } else if (strcmp(s, "narrow") == 0) {
            DO(bk4819_set_filter_word(&dev, bk4819_reg43_word(4, 2, 6, 0, false)));
        }
        DO(bk4819_set_filter_word(&dev, bk4819_reg43_word(3, 2, 1, 1, false)));
    }
    if (IS("set_filter_bandwidth_egz")) {
        /* KB table: wide rf4 weak 2|4 lpf6 mode2; narrow rf4 weak 2|4 lpf0 mode0 */
        uint8_t weak;
        NEED(gv_arg_str(v, "bandwidth", &s));
        NEED(gv_arg_int(v, "weak_no_different", &a));
        weak = a != 0 ? 4u : 2u;
        if (strcmp(s, "wide") == 0) {
            DO(bk4819_set_filter_word(&dev, bk4819_reg43_word(4, weak, 6, 2, false)));
        }
        DO(bk4819_set_filter_word(&dev, bk4819_reg43_word(4, weak, 0, 0, false)));
    }
    if (IS("set_filter_bandwidth_nicfw")) {
        /* KB table: AM = rf0 weak0 lpf0, 25 kHz bandwidth mode (2) */
        DO(bk4819_set_filter_word(&dev, bk4819_reg43_word(0, 0, 0, 2, false)));
    }
    if (IS("set_filter_bandwidth_ladder")) {
        int i;
        uint8_t weak;
        NEED(gv_arg_str(v, "chip", &s));
        NEED(gv_arg_int(v, "step_khz", &a));
        i = ladder_index(a);
        if (i < 0) {
            return GV_RC_BAD_ARGS;
        }
        weak = strcmp(s, "hawk5") == 0 ? lad_rf[i] : lad_weak[i]; /* hawk5: weak = rf */
        DO(bk4819_set_filter_word(&dev,
                                  bk4819_reg43_word(lad_rf[i], weak, lad_af[i], lad_bs[i], false)));
    }
    if (IS("set_filter_bandwidth_spectrum")) {
        NEED(gv_arg_int(v, "step_10hz", &a));
        DO(bk4819_set_filter_word(&dev, bk4819_reg43_for_step((uint16_t)a)));
    }
    if (IS("set_af")) {
        NEED(gv_arg_int(v, "route", &a));
        DO(bk4819_set_af_route(&dev, (bk4819_af_route_t)a));
    }
    if (IS("set_modulation")) {
        bk4819_modulation_t mod = BK4819_MOD_FM;
        NEED(gv_arg_str(v, "mode", &s));
        if (strcmp(s, "AM") == 0) {
            mod = BK4819_MOD_AM;
        } else if (strcmp(s, "USB") == 0) {
            mod = BK4819_MOD_USB;
        }
        DO(bk4819_set_modulation(&dev, mod));
    }
    if (IS("enter_bypass")) {
        NEED(gv_arg_int(v, "reg47_shadow", &a));
        NEED(gv_arg_int(v, "reg7e_shadow", &b));
        m->regs[BK4819_REG_47] = (uint16_t)a; /* the driver reads both registers first */
        m->regs[BK4819_REG_7E] = (uint16_t)b;
        DO(bk4819_enter_bypass(&dev));
    }
    if (IS("exit_bypass")) {
        DO(bk4819_exit_bypass(&dev));
    }
    if (IS("set_flat_audio")) {
        NEED(gv_arg_int(v, "enable", &a));
        DO(bk4819_set_flat_audio(&dev, a != 0));
    }
    if (IS("set_af_gain")) {
        NEED(gv_arg_int(v, "gain1", &a));
        NEED(gv_arg_int(v, "gain2", &b));
        NEED(gv_arg_int(v, "dac", &c));
        DO(bk4819_set_af_gain(&dev, (uint8_t)a, (uint8_t)b, (uint8_t)c));
    }

    /* ---- TX audio, deviation, PA ------------------------------------------------------ */
    if (IS("set_mic_gain")) {
        NEED(gv_arg_int(v, "level", &a));
        DO(bk4819_set_mic_gain(&dev, (uint8_t)a));
    }
    if (IS("set_tx_deviation_scaled")) {
        /* sfotis: dev * 0x5B, REG_40 written whole; model starts with REG_40 = 0 */
        NEED(gv_arg_int(v, "deviation", &a));
        DO(bk4819_set_tx_deviation(&dev, (uint16_t)(a * 0x5B)));
    }
    if (IS("set_tx_deviation_rmw")) {
        NEED(gv_arg_int(v, "deviation", &a));
        DO(bk4819_set_tx_deviation(&dev, (uint16_t)(a * 10)));
    }
    if (IS("set_tx_deviation_nicfw")) {
        /* nicFW: dev * 19 (minus 1 when narrow); chip at reset (REG_40 = 0x34D0) */
        NEED(gv_arg_int(v, "deviation", &a));
        NEED(gv_arg_int(v, "narrow", &b));
        m->regs[BK4819_REG_40] = BK4819_REG_40_RESET;
        DO(bk4819_set_tx_deviation(&dev, (uint16_t)(a * 19 - (b != 0 ? 1 : 0))));
    }
    if (IS("set_power_amplifier")) {
        NEED(gv_arg_int(v, "bias", &a));
        NEED(gv_arg_int(v, "freq_10hz", &b));
        DO(bk4819_set_pa(&dev, (uint8_t)a, (uint32_t)b));
    }
    if (IS("tx_single_tone")) {
        NEED(gv_arg_int(v, "hz", &a));
        NEED(gv_arg_int(v, "gain", &b));
        NEED(gv_arg_int(v, "loopback", &c));
        DO(bk4819_tx_single_tone(&dev, (uint16_t)a, (uint8_t)b, c != 0));
    }
    if (IS("roger_beep")) {
        NEED(gv_arg_int(v, "tone1_hz", &a));
        NEED(gv_arg_int(v, "tone2_hz", &b));
        NEED(gv_arg_int(v, "ms_each", &c));
        DO(bk4819_roger_beep(&dev, (uint16_t)a, (uint16_t)b, (uint16_t)c));
    }

    /* ---- squelch ---------------------------------------------------------------------- */
    if (IS("setup_squelch")) {
        bk4819_squelch_cfg_t cfg;
        NEED(gv_arg_int(v, "open_rssi", &a));
        cfg.open_rssi = (uint8_t)a;
        NEED(gv_arg_int(v, "close_rssi", &a));
        cfg.close_rssi = (uint8_t)a;
        NEED(gv_arg_int(v, "open_noise", &a));
        cfg.open_noise = (uint8_t)a;
        NEED(gv_arg_int(v, "close_noise", &a));
        cfg.close_noise = (uint8_t)a;
        NEED(gv_arg_int(v, "open_glitch", &a));
        cfg.open_glitch = (uint8_t)a;
        NEED(gv_arg_int(v, "close_glitch", &a));
        cfg.close_glitch = (uint8_t)a;
        DO(bk4819_setup_squelch(&dev, &cfg));
    }
    if (IS("set_squelch_mode")) {
        NEED(gv_arg_str(v, "mode", &s));
        DO(bk4819_set_squelch_mode(&dev, strcmp(s, "rssi_glitch") == 0 ? 0xAAu : 0x88u));
    }

    /* ---- AGC -------------------------------------------------------------------------- */
    if (IS("init_agc_default")) {
        DO(bk4819_agc_load_defaults(&dev));
    }
    if (IS("init_agc_am")) {
        DO(bk4819_agc_load_am(&dev));
    }
    if (IS("set_agc")) {
        NEED(gv_arg_int(v, "enable", &a));
        DO(bk4819_set_agc(&dev, a != 0));
    }
    if (IS("set_agc_fixed_index")) {
        NEED(gv_arg_int(v, "index", &a));
        DO(bk4819_set_agc_fixed_index(&dev, (int8_t)a));
    }
    if (IS("set_agc_manual_gain")) {
        NEED(gv_arg_int(v, "gain_index", &a));
        DO(bk4819_set_agc_manual_gain(&dev, (uint8_t)a));
    }
    if (IS("am_fix_tick")) {
        bk4819_am_fix_t st;
        NEED(gv_arg_int(v, "table_index", &a));
        st.index = (uint8_t)a;
        NEED(gv_arg_int(v, "prev_rssi", &a));
        st.prev_rssi = (uint16_t)a;
        NEED(gv_arg_int(v, "hold_counter", &a));
        st.hold = (uint8_t)a;
        NEED(gv_arg_int(v, "rssi_raw", &a));
        m->regs[BK4819_REG_67] = (uint16_t)a; /* the tick reads REG_67 itself */
        DO(bk4819_am_fix_tick(&dev, &st));
    }

    /* ---- sub-tones -------------------------------------------------------------------- */
    if (IS("tone_word")) {
        NEED(gv_arg_int(v, "hz", &a));
        return (int)bk4819_tone_word_hz((uint16_t)a);
    }
    if (IS("ctcss_tx_setup")) {
        NEED(gv_arg_int(v, "dhz", &a));
        NEED(gv_arg_int(v, "level", &b));
        DO(bk4819_ctcss_tx_setup(&dev, (uint16_t)a, (uint8_t)b));
    }
    if (IS("ctcss_rx_setup")) {
        NEED(gv_arg_int(v, "level", &b));
        if (gv_has_arg(v, "mode_1050")) {
            DO(bk4819_ctcss_1050_detect_setup(&dev, (uint8_t)b));
        }
        NEED(gv_arg_int(v, "dhz", &a));
        DO(bk4819_ctcss_rx_setup(&dev, (uint16_t)a, (uint8_t)b));
    }
    if (IS("ctcss_rx_setup_no_tone")) {
        NEED(gv_arg_int(v, "level", &a));
        DO(bk4819_ctcss_rx_setup_no_tone(&dev, (uint8_t)a));
    }
    if (IS("subtone_disable")) {
        DO(bk4819_subtone_disable(&dev));
    }
    if (IS("subtone_scan_arm")) {
        DO(bk4819_subtone_scan_arm(&dev));
    }
    if (IS("tail_clear")) {
        DO(bk4819_tail_clear(&dev));
    }
    if (IS("ctcss_tail_tx")) {
        bk4819_tail_kind_t k = BK4819_TAIL_TONE55;
        uint8_t level = 0;
        NEED(gv_arg_str(v, "kind", &s));
        if (strcmp(s, "phase_shift") == 0) {
            NEED(gv_arg_int(v, "degrees", &a));
            k = a == 120   ? BK4819_TAIL_PHASE_120
                : a == 180 ? BK4819_TAIL_PHASE_180
                           : BK4819_TAIL_PHASE_240;
        } else {
            NEED(gv_arg_int(v, "level", &a));
            level = (uint8_t)a;
        }
        DO(bk4819_tail_tx(&dev, k, level));
    }
    if (IS("dcs_tail_tx")) {
        NEED(gv_arg_int(v, "level", &a));
        DO(bk4819_tail_tx(&dev, BK4819_TAIL_DCS_134_4, (uint8_t)a));
    }
    if (IS("ctcss_scan_result")) {
        bool found = false;
        uint16_t dhz = 0;
        NEED(gv_arg_int(v, "snap_to_standard", &a));
        NEED(bk4819_ctcss_scan_result(&dev, a != 0, &found, &dhz));
        if (found) {
            gv_out_key(m, "dhz", dhz);
        }
        return 0;
    }
    if (IS("dcs_codeword")) {
        uint16_t oct = 0;
        NEED(gv_arg_str(v, "code_octal", &s));
        NEED(octal_digits(s, &oct));
        NEED(gv_arg_int(v, "inverted", &a));
        return (int)bk4819_dcs_codeword(bk4819_dcs_code9_from_octal(oct), a != 0);
    }
    if (IS("dcs_setup")) {
        uint16_t oct = 0;
        NEED(gv_arg_str(v, "code_octal", &s));
        NEED(octal_digits(s, &oct));
        NEED(gv_arg_int(v, "inverted", &a));
        NEED(gv_arg_int(v, "level", &b));
        DO(bk4819_dcs_setup(&dev, bk4819_dcs_code9_from_octal(oct), a != 0, (uint8_t)b));
    }
    if (IS("dcs_scan_result")) {
        bool found = false, b24 = false;
        uint32_t word = 0;
        uint16_t code9 = 0;
        NEED(bk4819_dcs_scan_result(&dev, &found, &word, &b24));
        if (found) {
            gv_out_key(m, "word", word);
            gv_out_key(m, "bits24", b24 ? 1 : 0);
            if (!bk4819_dcs_decode_word(word, &code9)) {
                return GV_RC_BAD_ARGS;
            }
            /* octal digits of the 9-bit code, as a decimal number: 023 -> 23 */
            gv_out_key(m, "code_octal",
                       ((code9 >> 6) & 7) * 100 + ((code9 >> 3) & 7) * 10 + (code9 & 7));
        }
        return 0;
    }
    if (IS("dcs_rx_polarity")) {
        uint8_t pol = 0xFF;
        NEED(bk4819_dcs_rx_polarity(&dev, &pol));
        /* REG_0C<15:14>: 1 = positive, 2 = negative */
        return v->result.kind == GV_STR && ((pol == 1 && strcmp(v->result.s, "positive") == 0) ||
                                            (pol == 2 && strcmp(v->result.s, "negative") == 0))
                   ? 0
                   : GV_RC_BAD_ARGS;
    }
    if (IS("set_interrupt_mask_ctcss_rx") || IS("set_interrupt_mask_dcs_rx")) {
        bool ct = IS("set_interrupt_mask_ctcss_rx");
        NEED(gv_arg_int(v, "vox", &a));
        NEED(gv_arg_int(v, "dtmf", &b));
        DO(bk4819_irq_set_mask(&dev, bk4819_irq_rx_mask(ct, !ct, a != 0, b != 0)));
    }

    /* ---- DTMF, 5-tone ----------------------------------------------------------------- */
    if (IS("dtmf_load_coefficients")) {
        DO(bk4819_dtmf_load_coefficients(&dev));
    }
    if (IS("dtmf_rx_enable")) {
        NEED(gv_arg_int(v, "threshold", &a));
        NEED(gv_arg_int(v, "max_symbols", &b));
        DO(bk4819_dtmf_rx_enable(&dev, (uint8_t)a, (uint8_t)b));
    }
    if (IS("dtmf_rx_disable")) {
        DO(bk4819_dtmf_rx_disable(&dev));
    }
    if (IS("dtmf_rx_symbol")) {
        char sym = 0;
        NEED(bk4819_dtmf_rx_symbol(&dev, &sym));
        return v->result.kind == GV_STR && v->result.s[0] == sym ? 0 : GV_RC_BAD_ARGS;
    }
    if (IS("dtmf_set_symbol")) {
        NEED(gv_arg_str(v, "symbol", &s));
        DO(bk4819_dtmf_set_symbol(&dev, s[0]));
    }
    if (IS("dtmf_play_digit")) {
        NEED(gv_arg_str(v, "symbol", &s));
        NEED(gv_arg_int(v, "loopback", &a));
        NEED(gv_arg_int(v, "gain", &b));
        DO(bk4819_dtmf_play_digit(&dev, s[0], a != 0, (uint8_t)b));
    }
    if (IS("dtmf_tx_end")) {
        DO(bk4819_dtmf_tx_end(&dev));
    }
    if (IS("five_tone_word")) {
        NEED(gv_arg_int(v, "symbol", &a));
        return (int)bk4819_five_tone_word((uint8_t)a);
    }
    if (IS("five_tone_tx")) {
        const long long *l = NULL;
        uint8_t sy[16];
        size_t n = 0, i;
        NEED(gv_arg_list(v, "symbols", &l, &n));
        NEED(gv_arg_int(v, "tone_ms", &a));
        if (n > sizeof sy) {
            return GV_RC_BAD_ARGS;
        }
        for (i = 0; i < n; i++) {
            sy[i] = (uint8_t)l[i];
        }
        DO(bk4819_five_tone_tx(&dev, sy, n, (uint16_t)a));
    }
    if (IS("five_tone_rx_enable")) {
        NEED(gv_arg_int(v, "threshold", &a));
        DO(bk4819_five_tone_rx_enable(&dev, (uint8_t)a));
    }

    /* ---- scrambler -------------------------------------------------------------------- */
    if (IS("scrambler_word")) {
        NEED(gv_arg_int(v, "hz", &a));
        return (int)bk4819_scrambler_word_hz((uint16_t)a);
    }
    if (IS("scrambler_enable")) {
        NEED(gv_arg_int(v, "step", &a));
        DO(bk4819_scrambler_enable_step(&dev, (uint8_t)a));
    }
    if (IS("scrambler_enable_hz")) {
        NEED(gv_arg_int(v, "hz", &a));
        DO(bk4819_scrambler_enable_hz(&dev, (uint16_t)a));
    }
    if (IS("scrambler_disable")) {
        DO(bk4819_scrambler_disable(&dev));
    }

    /* ---- FSK, MDC1200, APRS ----------------------------------------------------------- */
    if (IS("fsk_configure")) {
        NEED(gv_arg_int(v, "baud", &a));
        NEED(gv_arg_int(v, "bytes", &b));
        NEED(gv_arg_int(v, "crc", &c));
        DO(bk4819_fsk_configure(&dev, (uint16_t)a, (uint16_t)b, c != 0));
    }
    if (IS("fsk_reset")) {
        NEED(gv_arg_int(v, "delay_ms", &a));
        DO(bk4819_fsk_reset(&dev, (uint16_t)a));
    }
    if (IS("fsk_roger_burst")) {
        NEED(gv_arg_int(v, "wait_ms", &a));
        DO(bk4819_fsk_roger_burst(&dev, (uint16_t)a));
    }
    if (IS("fsk_rx_start")) {
        NEED(gv_arg_int(v, "scramble", &a));
        DO(bk4819_fsk_rx_start(&dev, a != 0));
    }
    if (IS("fsk_tx_packet")) {
        const long long *l = NULL;
        uint16_t w[16];
        size_t n = 0, i;
        NEED(gv_arg_list(v, "words", &l, &n));
        NEED(gv_arg_int(v, "scramble", &a));
        if (n > 16u) {
            return GV_RC_BAD_ARGS;
        }
        for (i = 0; i < n; i++) {
            w[i] = (uint16_t)l[i];
        }
        DO(bk4819_fsk_tx_packet(&dev, w, n, a != 0));
    }
    if (IS("fsk_rx_service")) {
        uint16_t out[8], flags = 0;
        size_t n = 0, i;
        NEED(gv_arg_int(v, "words_per_interrupt", &a));
        NEED(bk4819_fsk_rx_service(&dev, (uint8_t)a, 0, out, 8, &n, &flags));
        /* result {"words": [...]}: compare the list here, publish the key for the runner */
        for (i = 0; i < v->result.nmap; i++) {
            if (strcmp(v->result.map[i].key, "words") == 0) {
                const gv_value_t *w = &v->result.map[i].v;
                size_t k;
                if (w->n != n) {
                    return GV_RC_BAD_ARGS;
                }
                for (k = 0; k < n; k++) {
                    if (w->list[k] != (long long)out[k]) {
                        return GV_RC_BAD_ARGS;
                    }
                }
                gv_out_key(m, "words", (long long)n);
            }
        }
        return 0;
    }
    if (IS("mdc1200_rx_setup")) {
        DO(bk4819_mdc1200_rx_setup(&dev));
    }
    if (IS("aprs_rx_setup")) {
        DO(bk4819_aprs_rx_setup(&dev));
    }

    (void)b;
    (void)c;
    return GV_RC_UNKNOWN_OP;
}

static const gv_divergence_t divergences[] = {
    {"", ""}, /* {vector name, reason} */
    {"init_a36plus",
     "init profile not provided: 48-write A36plus list (extra REG_53/1E/2A/28/2C/4B/77/26/4E/4F/"
     "74/44/45/29/40/31 rows, REG_1F = 0xA656) has no driver profile; KB sequences/init.md, "
     "conflicts C005/C012/C019"},
    {"init_talkpod_a36_stock_style",
     "init profile not provided: 45-write Talkpod A36 list (REG_1F = 0xA656, extra tuning rows) "
     "has no driver profile; KB sequences/init.md, conflicts C005/C012/C019"},
    {"init_rt890_oefw_before_af_response",
     "partial (prefix) init of the RT-890 OEFW list, stops before the AF response rows; the "
     "driver only exposes complete init profiles (K5, BEKEN, NICFW, RT470X); KB sequences/init.md"},
    {"rfa_squelch_setup_hawk5_level5",
     "hawk5 level-to-threshold table and 4-write (REG_4D/4E/4F/78 only, no REG_70/REG_47/RX on) "
     "variant not provided by the driver; KB sequences/squelch.md, conflict C026"},
};

int main(void) {
    int fails = gv_run_suite("golden_bk4819", bk4819_golden, bk4819_golden_count, dispatch,
                             divergences + 1, sizeof divergences / sizeof divergences[0] - 1);
    return fails == 0 ? 0 : 1;
}
