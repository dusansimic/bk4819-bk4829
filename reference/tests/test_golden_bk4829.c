/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/*
 * Golden vectors for the BK4829 driver (generated table: golden/bk4829_golden.h).
 *
 * dispatch() maps each vector op to driver calls; variants come from the `variant` argument
 * (K1 / RT-950 style enums of the driver). Vectors the driver deliberately does not reproduce
 * are listed in divergences[] with the reason; they are never silently skipped.
 */
#include <stdio.h>
#include <string.h>

#include "bk4829.h"
#include "bk4829_golden.h"
#include "golden_runner.h"

#define IS(s) (strcmp(op, (s)) == 0)
#define NEED(call)                                                                                 \
    do {                                                                                           \
        if ((call) != 0) {                                                                         \
            return GV_RC_BAD_ARGS;                                                                 \
        }                                                                                          \
    } while (0)

static bool var_is(const gv_vector_t *v, const char *want) {
    const char *s = NULL;
    return gv_arg_str(v, "variant", &s) == 0 && strcmp(s, want) == 0;
}

/* Variant argument, falling back to a substring of the vector name (e.g. "..._rt950_style"). */
static bool is_rt950(const gv_vector_t *v) {
    return var_is(v, "rt950") || var_is(v, "rt950_stock") ||
           (!gv_has_arg(v, "variant") && strstr(v->name, "rt950") != NULL);
}

static int dispatch(const gv_vector_t *v, mock_t *m) {
    const char *op = v->op;
    bk4829_t dev;
    long long a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0;
    const char *s = NULL;
    int rc;

    (void)bk4829_attach(&dev, &m->hal);

    /* ---- lifecycle ---------------------------------------------------------------------- */
    if (IS("reset")) {
        return bk4829_reset(&dev);
    }
    if (IS("init")) {
        return bk4829_init(&dev, var_is(v, "rt950_stock") ? BK4829_INIT_RT950 : BK4829_INIT_K1);
    }
    if (IS("idle")) {
        return bk4829_idle(&dev);
    }
    if (IS("sleep")) {
        return bk4829_sleep(&dev);
    }
    if (IS("wake")) {
        return bk4829_wake(&dev, 0);
    }
    if (IS("probe_id")) {
        return bk4829_probe(&dev) == 0 ? 1 : 0;
    }
    if (IS("read_chip_id")) {
        uint16_t id = 0;
        rc = bk4829_read_chip_id(&dev, &id);
        return rc != 0 ? rc : (int)id;
    }

    /* ---- RX path ---------------------------------------------------------------------- */
    if (IS("set_frequency")) {
        NEED(gv_arg_int(v, "hz", &a));
        return bk4829_set_frequency(&dev, (uint32_t)a);
    }
    if (IS("rx_on")) {
        return bk4829_rx_on(&dev, is_rt950(v) ? BK4829_RX_RT950 : BK4829_RX_K1);
    }
    if (IS("rx_off")) {
        return bk4829_rx_off(&dev);
    }
    if (IS("tune_rx") || IS("tune_rx_fast")) {
        bk4829_rx_style_t st = IS("tune_rx_fast") ? BK4829_RX_K1_FAST
                               : is_rt950(v)      ? BK4829_RX_RT950
                                                  : BK4829_RX_K1;
        NEED(gv_arg_int(v, "hz", &a));
        return bk4829_tune_rx(&dev, (uint32_t)a, st);
    }
    if (IS("set_bandwidth")) {
        bk4829_bw_preset_t p = BK4829_BW_WIDE;
        NEED(gv_arg_str(v, "width", &s));
        if (strcmp(s, "narrow") == 0) {
            p = is_rt950(v) ? BK4829_BW_NARROW_RT950 : BK4829_BW_NARROW_K1;
        }
        return bk4829_set_bandwidth(&dev, p);
    }
    if (IS("set_demodulator")) {
        NEED(gv_arg_str(v, "mode", &s));
        return bk4829_set_demodulator(&dev,
                                      strcmp(s, "am") == 0 ? BK4829_DEMOD_AM : BK4829_DEMOD_FM,
                                      is_rt950(v) ? BK4829_PROFILE_RT950 : BK4829_PROFILE_K1);
    }
    if (IS("set_af_route")) {
        NEED(gv_arg_str(v, "route", &s));
        /* REG_47 = 0x6042 | (route << 8): mute 0, normal 1, tone 2 (sequences/rx.md 4). */
        a = strcmp(s, "mute") == 0 ? 0 : strcmp(s, "normal") == 0 ? 1 : 2;
        return bk4829_set_af_route(&dev, (uint8_t)a);
    }
    if (IS("set_rx_audio_level")) {
        /* RT-950 stock: gain2 = 0x2B, DAC gain 15 (REG_48.md). */
        return bk4829_set_rx_audio_level(&dev, 0x2B, 15);
    }
    if (IS("program_squelch")) {
        bk4829_squelch_cfg_t cfg;
        NEED(gv_arg_int(v, "rssi_open", &a));
        NEED(gv_arg_int(v, "rssi_close", &b));
        NEED(gv_arg_int(v, "noise_open", &c));
        NEED(gv_arg_int(v, "noise_close", &d));
        NEED(gv_arg_int(v, "glitch_open", &e));
        NEED(gv_arg_int(v, "glitch_close", &f));
        cfg.rssi_open = (uint8_t)a;
        cfg.rssi_close = (uint8_t)b;
        cfg.noise_open = (uint8_t)c;
        cfg.noise_close = (uint8_t)d;
        cfg.glitch_open = (uint8_t)e;
        cfg.glitch_close = (uint8_t)f;
        return bk4829_program_squelch(&dev, &cfg,
                                      is_rt950(v) ? BK4829_SQL_ORDER_RT950 : BK4829_SQL_ORDER_K1);
    }
    if (IS("set_squelch_open_delay")) {
        NEED(gv_arg_int(v, "delay", &a));
        return bk4829_set_squelch_open_delay(&dev, (uint8_t)a);
    }
    if (IS("read_rssi_dbm")) {
        int16_t dbm = 0;
        rc = bk4829_read_rssi_dbm(&dev, &dbm);
        return rc != 0 ? rc : (int)dbm;
    }
    if (IS("read_interrupts")) {
        uint16_t fl = 0;
        rc = bk4829_irq_poll(&dev, &fl);
        return rc != 0 ? rc : (int)fl;
    }
    if (IS("freq_scan")) {
        return bk4829_freq_scan_start(&dev, is_rt950(v) ? 2u : 0u);
    }
    if (IS("freq_scan_result")) {
        uint32_t hz = 0;
        rc = bk4829_freq_scan_read(&dev, &hz);
        return rc != 0 ? rc : (int)hz;
    }

    /* ---- sub-tones -------------------------------------------------------------------- */
    if (IS("subtone_scan_read")) {
        bk4829_subtone_result_t r;
        uint32_t scale = BK4829_CTCSS_SCAN_SCALE_BENCH;
        if (gv_arg_str(v, "scale", &s) == 0 && strncmp(s, "vendor", 6) == 0) {
            scale = BK4829_CTCSS_SCAN_SCALE_VENDOR;
        }
        rc = bk4829_subtone_scan_read(&dev, scale, &r);
        if (rc != 0) {
            return rc;
        }
        if (r.kind == BK4829_SCAN_CTCSS) {
            gv_out_key(m, "ctcss_dhz", r.ctcss_dhz);
        } else if (r.kind == BK4829_SCAN_DCS) {
            gv_out_key(m, "dcs_word", r.dcs_word);
        }
        return 0;
    }
    if (IS("subtone_scan_on")) {
        return bk4829_subtone_scan_start(&dev, 0x33);
    }
    if (IS("ctcss_rx")) {
        NEED(gv_arg_int(v, "dhz", &a));
        if (var_is(v, "k1")) {
            /* K1 stock enables RX and TX CTCSS together: REG_51 = 0x9000 | gain, REG_07 only. */
            return bk4829_ctcss_tx(&dev, (uint16_t)a, 0x40);
        }
        return bk4829_ctcss_rx(&dev, (uint16_t)a, 0x4A); /* Ferrite gain 0x4A */
    }
    if (IS("ctcss_tx")) {
        /* Ferrite: RX configuration, then read REG_51 back and set bit 15. */
        NEED(gv_arg_int(v, "dhz", &a));
        rc = bk4829_ctcss_rx(&dev, (uint16_t)a, 0x4A);
        return rc != 0 ? rc : bk4829_modify_reg(&dev, BK4829_REG_51, 0x8000u, 0x8000u);
    }
    if (IS("dcs_set")) {
        const char *code = NULL;
        NEED(gv_arg_str(v, "code_octal", &code));
        NEED(gv_arg_int(v, "inverted", &a));
        /* code_octal is an octal number written in decimal digits ("023" -> 23). */
        b = (code[0] - '0') * 100 + (code[1] - '0') * 10 + (code[2] - '0');
        return bk4829_dcs_set(&dev, (uint16_t)b, a != 0, var_is(v, "k10pro") ? 0x20 : 0x33);
    }
    if (IS("tail_detect")) {
        return bk4829_tail_detect(&dev);
    }
    if (IS("tail_tx")) {
        bk4829_tail_t k = BK4829_TAIL_TONE_55HZ;
        NEED(gv_arg_str(v, "kind", &s));
        if (strcmp(s, "dcs_134") == 0) {
            k = BK4829_TAIL_DCS_134HZ;
        } else if (strcmp(s, "shift") == 0) {
            NEED(gv_arg_int(v, "phase", &a));
            k = a == 1   ? BK4829_TAIL_SHIFT_120
                : a == 2 ? BK4829_TAIL_SHIFT_180
                         : BK4829_TAIL_SHIFT_240;
        }
        b = var_is(v, "k1") ? 0x40 : 0; /* dev arg for rt950; REG_51 gain of the K1 tails */
        (void)gv_arg_int(v, "dev", &b);
        return bk4829_tail_tx(&dev, k, (uint8_t)b);
    }

    /* ---- TX path ---------------------------------------------------------------------- */
    if (IS("tx_audio_mute")) {
        NEED(gv_arg_int(v, "mute", &a));
        return bk4829_tx_audio_mute(&dev, a != 0);
    }
    if (IS("tx_on")) {
        return bk4829_tx_on(&dev);
    }
    if (IS("tx_off")) {
        return bk4829_tx_off(&dev,
                             var_is(v, "k10pro") ? BK4829_TX_OFF_K10PRO : BK4829_TX_OFF_RT950);
    }
    if (IS("tx_key_up_voice")) {
        NEED(gv_arg_int(v, "hz", &a));
        NEED(gv_arg_int(v, "narrow", &b));
        NEED(gv_arg_int(v, "reg7d", &c));
        return bk4829_tx_key_up(&dev, (uint32_t)a, b != 0, (uint16_t)c);
    }
    if (IS("set_mic_gain")) {
        NEED(gv_arg_int(v, "gain", &a));
        return bk4829_set_mic_gain(&dev, (uint8_t)a);
    }
    if (IS("set_tx_deviation")) {
        return bk4829_set_tx_deviation(&dev, 0x50Au);
    }
    if (IS("pa_word")) {
        NEED(gv_arg_int(v, "bias", &a));
        NEED(gv_arg_int(v, "freq_10hz", &b));
        return bk4829_set_pa(&dev, (uint8_t)a, (uint32_t)b * 10u);
    }
    if (IS("tones")) {
        NEED(gv_arg_int(v, "f1", &a));
        NEED(gv_arg_int(v, "g1", &b));
        NEED(gv_arg_int(v, "f2", &c));
        NEED(gv_arg_int(v, "g2", &d));
        return bk4829_tones_set(&dev, (uint16_t)a, (uint8_t)b, (uint16_t)c, (uint8_t)d);
    }
    if (IS("tone_tx")) {
        NEED(gv_arg_int(v, "hz", &a));
        return bk4829_tone_tx(&dev, (uint16_t)a, 0x17);
    }
    if (IS("tx_modulation_switch")) {
        NEED(gv_arg_int(v, "wide", &a));
        if (gv_arg_int(v, "f1", &b) == 0) {
            NEED(gv_arg_int(v, "f2", &c));
            return bk4829_tx_switch_to_tones(&dev, a != 0, (uint16_t)b, (uint16_t)c, 0x45);
        }
        return bk4829_tx_switch_to_voice(&dev, a != 0);
    }

    /* ---- FSK -------------------------------------------------------------------------- */
    if (IS("fsk_read_word")) {
        uint8_t by[2] = {0, 0};
        rc = bk4829_fsk_read_bytes(&dev, by);
        if (rc == 0) {
            long long l[2];
            l[0] = by[0];
            l[1] = by[1];
            gv_out_list(m, l, 2);
        }
        return rc;
    }
    if (IS("fsk_rx_arm") || IS("fsk_rx_clear") || IS("fsk_tx_end") || IS("fsk_send") ||
        IS("fsk_setup")) {
        bk4829_fsk_cfg_t cfg;
        if (var_is(v, "ferrite")) {
            /* Ferrite: POCSAG profile with tone 2 gain 0x2C, 2036 byte frame, REG_5E untouched. */
            long long baud = 1200;
            (void)gv_arg_int(v, "baud", &baud);
            bk4829_fsk_cfg_pocsag(&cfg, (uint16_t)baud);
            cfg.tone2_gain = 0x2C;
            cfg.length = 2036;
            cfg.fifo_thr = -1;
            if (gv_arg_int(v, "scramble", &a) == 0) {
                cfg.scramble = a != 0;
            }
        } else if (var_is(v, "k1_aircopy")) {
            bk4829_fsk_cfg_aircopy(&cfg, 72);
            if (gv_arg_int(v, "scramble", &a) == 0) {
                cfg.scramble = a != 0;
            }
        } else {
            bk4829_fsk_cfg_pocsag(&cfg, 1200);
        }
        if (IS("fsk_rx_arm")) {
            return bk4829_fsk_rx_arm(&dev, &cfg);
        }
        if (IS("fsk_rx_clear")) {
            return bk4829_fsk_rx_clear(&dev, &cfg);
        }
        if (IS("fsk_tx_end")) {
            return bk4829_fsk_tx_end(&dev, &cfg);
        }
        if (IS("fsk_setup")) {
            return bk4829_fsk_tx_configure(&dev, &cfg);
        }
        {
            const long long *w = NULL;
            size_t n = 0, i;
            uint16_t words[8];
            NEED(gv_arg_list(v, "words", &w, &n));
            if (n > 8u) {
                return GV_RC_BAD_ARGS;
            }
            for (i = 0; i < n; i++) {
                words[i] = (uint16_t)w[i];
            }
            return bk4829_fsk_send(&dev, &cfg, words, n, 100);
        }
    }

    (void)b;
    (void)c;
    (void)d;
    (void)e;
    (void)f;
    (void)g;
    (void)h;
    return GV_RC_NOT_WIRED;
}

static const gv_divergence_t divergences[] = {
    {"", ""}, /* sentinel, skipped */
    /* REG_48 */
    {"af_gain_rx_rt950",
     "driver does a read-modify-write of REG_48 to preserve the undocumented bits 15:10 "
     "(registers/REG_48.md); the vector writes the absolute 0xB2BF with no read, so a zero "
     "model gives 0x02BF"},
    /* DCS polarity forms (ctcss.md section 3: equivalent on air, C048) */
    {"dcs_023i_k1",
     "K1 sends REG_51 = 0xA033 with the complemented word (0x07EC/0x809C); driver uses the "
     "equivalent BK4829 polarity-bit form 0x8033 with the normal word (C048, ctcss.md 3)"},
    {"dcs_023n_k10pro",
     "K10 Pro sends REG_51 = 0x8020 with the complemented word; driver uses the equivalent "
     "0xA020 with the normal word (C048, ctcss.md 3)"},
    /* C016: 55 Hz tail words */
    {"tail_detect_55hz_ferrite",
     "C016: driver follows K1/K10 Pro detect word 0x21CE (462); Ferrite/RT-950 quote 0x21CD (461)"},
    {"ctcss_tx_config_88_5_rt950",
     "C016: RT-950 sequence includes the 461 detect word 0x21CD and REG_52 write; driver detect "
     "word is 0x21CE and the CTCSS TX call does not write REG_52"},
    {"tail_tx_ctcss_55hz_k1",
     "C016: K1 vector uses TX tail word 0x046F (BK4819 convention); driver follows the BK4829 "
     "capture 0x0471 and writes REG_51, REG_07, REG_52 in that order"},
    /* FSK: one canonical order (PROVENANCE.md, Known deviations) */
    {"fsk_rx_pocsag_1200_ferrite",
     "fsk.md 2: Ferrite writes no modem-off preamble (REG_3F/59/58/02 = 0) and no trailing "
     "REG_02 = 0; driver uses one canonical order (off, configure, REG_59, clear, enable, "
     "REG_02 = 0, REG_3F)"},
    {"fsk_rx_pocsag_2400_ferrite",
     "fsk.md 2: canonical order differs as for the 1200 vector; also C039 rounding: driver tone "
     "word for 2400 baud is 0x60CB (rounded), vector 0x60CA (truncated)"},
    {"fsk_rx_pocsag_1200_k1",
     "fsk.md 1: K1 writes REG_58 = 0xC1 after REG_5E; driver writes it first inside "
     "configure (same register set, different order, order_matters)"},
    {"fsk_setup_aircopy_1200_k1",
     "fsk.md 3: driver fsk_tx_configure writes REG_58, 70, 72, then sync REG_5A/5B (reset "
     "values) and REG_5C/5D/5E; vector order is 70, 72, 58 and has no sync writes"},
    {"fsk_send_aircopy_no_scramble",
     "fsk.md 3: vector ends with REG_30 = 0 (K1 board step outside the modem); driver stops "
     "after fsk_tx_end"},
    {"fsk_send_aircopy_scrambled_k1",
     "fsk.md 3: vector ends with REG_30 = 0 (K1 board step outside the modem); driver stops "
     "after fsk_tx_end"},
    {"fsk_send_ferrite",
     "fsk.md 3: vector stops after TX enable (no poll, no end); driver fsk_send always runs "
     "fsk_tx_end (REG_02 = 0, REG_3F, REG_59 base)"},
    /* K10 Pro composites: the driver exposes primitives only */
    {"tone_burst_1750_k10pro",
     "K10 Pro composite (REG_33, 36, 50, tones, 47, 30 in one order); no single driver entry "
     "point, driver offers tone_tx/tx_audio_mute/set_pa as separate calls"},
    {"tx_prepare_chip_k10pro",
     "K10 Pro composite TX preparation (REG_43, 24, 7D, freq, 47, 7E, 50, 36, 52, 37, 30); "
     "driver provides tx_key_up in RT-950 order only (tx.md 1), K10 Pro init variant not provided"},
    {"fsk_tx_digital_roger_k10pro",
     "K10 Pro digital roger beep composite (REG_47/58/72/70/5D, REG_59 control and 7 FIFO "
     "words); not implemented as one driver call"},
};

int main(void) {
    int fails = gv_run_suite("golden_bk4829", bk4829_golden, bk4829_golden_count, dispatch,
                             divergences + 1, sizeof divergences / sizeof divergences[0] - 1);
    return fails == 0 ? 0 : 1;
}
