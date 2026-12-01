/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/*
 * BK4819 unit tests: pure helpers (frequency, tone, CTCSS, DCS, dBm, trims, AM fix, PA bias)
 * and a pin-level versus transaction-level comparison of the register log of every init
 * profile. Expected values are derived from the KB formulas by hand (cited per block).
 */
#include <stdio.h>
#include <string.h>

#include "bk4819.h"
#include "mock_bus.h"
#include "test.h"

/* docs/bk4819/sequences/set-frequency.md, common/frequency-synthesis.md: word = hz / 10 */
static void test_frequency_words(void) {
    mock_t m;
    bk4819_t d;
    uint32_t w = 0;

    CHECK_EQ(bk4819_freq_to_word(0), 0);
    CHECK_EQ(bk4819_freq_to_word(18000000u), 1800000);
    CHECK_EQ(bk4819_freq_to_word(136000000u), 13600000);
    CHECK_EQ(bk4819_freq_to_word(145500000u), 14550000);
    CHECK_EQ(bk4819_freq_to_word(446006250u), 44600625); /* 10 Hz resolution, exact */
    CHECK_EQ(bk4819_freq_to_word(446006259u), 44600625); /* truncates */
    CHECK_EQ(bk4819_freq_to_word(1300000000u), 130000000);
    CHECK_EQ(bk4819_word_to_freq(14550000u), 145500000u);
    /* band edges: UHF starts at word 28 000 000 (280 MHz) */
    CHECK(!bk4819_word_is_uhf(27999999u));
    CHECK(bk4819_word_is_uhf(28000000u));
    CHECK(!bk4819_word_is_uhf(bk4819_freq_to_word(279999999u)));
    CHECK(bk4819_word_is_uhf(bk4819_freq_to_word(280000000u)));

    /* bus effect: low word to REG_38 first, then high word to REG_39 */
    mock_init_xfer(&m);
    bk4819_ctx_init(&d, &m.hal);
    CHECK_EQ(bk4819_set_frequency(&d, 145500000u), BK48XX_OK);
    CHECK_EQ(m.nwrites, 2);
    CHECK_EQ(m.wlog[0].reg, 0x38);
    CHECK_EQ(m.wlog[0].val, 14550000u & 0xFFFFu);
    CHECK_EQ(m.wlog[1].reg, 0x39);
    CHECK_EQ(m.wlog[1].val, 14550000u >> 16);
    CHECK_EQ(bk4819_get_frequency_word(&d, &w), BK48XX_OK);
    CHECK_EQ(w, 14550000);
    CHECK_EQ(bk4819_get_frequency_word(&d, NULL), BK48XX_EINVAL);
}

/* registers/REG_3B.md, sequences/set-frequency.md: word = 22656 + trim, |trim| <= 1000 */
static void test_crystal_trim(void) {
    mock_t m;
    bk4819_t d;

    CHECK_EQ(bk4819_xtal_trim_word(0), 22656);
    CHECK_EQ(bk4819_xtal_trim_word(-1000), 21656);
    CHECK_EQ(bk4819_xtal_trim_word(1000), 23656);
    mock_init_xfer(&m);
    bk4819_ctx_init(&d, &m.hal);
    CHECK_EQ(bk4819_set_crystal_trim(&d, 1000), BK48XX_OK);
    CHECK_EQ(bk4819_set_crystal_trim(&d, -1000), BK48XX_OK);
    CHECK_EQ(m.nwrites, 2);
    CHECK_EQ(m.wlog[1].reg, 0x3B);
    CHECK_EQ(m.wlog[1].val, 21656);
    CHECK_EQ(bk4819_set_crystal_trim(&d, 1001), BK48XX_EINVAL);
    CHECK_EQ(bk4819_set_crystal_trim(&d, -1001), BK48XX_EINVAL);
    CHECK_EQ(bk4819_set_crystal_trim(&d, 32767), BK48XX_EINVAL);
    CHECK_EQ(bk4819_set_crystal_trim(&d, -32768), BK48XX_EINVAL);
    CHECK_EQ(m.nwrites, 2); /* rejected values leave the bus untouched */
}

/* sequences/tones.md: tone word = f * 10.32444 (26 MHz family), rounded to nearest (C039) */
static void test_tone_words(void) {
    CHECK_EQ(bk4819_tone_word_hz(1000), 10324); /* 10324.44 */
    CHECK_EQ(bk4819_tone_word_hz(1200), 12389); /* 12389.33 */
    CHECK_EQ(bk4819_tone_word_hz(2400), 24779); /* 24778.66 -> up */
    CHECK_EQ(bk4819_tone_word_hz(3300), 34071); /* 34070.65 -> up */
    CHECK_EQ(bk4819_tone_word_hz(0), 0);
    CHECK_EQ(bk4819_tone_word_dhz(10000, BK4819_XTAL_FAMILY_26), 10324);
    CHECK_EQ(bk4819_tone_word_dhz(12000, BK4819_XTAL_FAMILY_26), 12389);
    /* the other crystal family (12.8 / 19.2 / 25.6 / 38.4 MHz) uses a different constant */
    CHECK(bk4819_tone_word_dhz(10000, BK4819_XTAL_FAMILY_OTHER) !=
          bk4819_tone_word_dhz(10000, BK4819_XTAL_FAMILY_26));
    CHECK_EQ(bk4819_tone_word_dhz(10000, BK4819_XTAL_FAMILY_OTHER), 10486);

    /* CTCSS TX word: f * 20.64888 (features/ctcss.md), rounded to nearest */
    CHECK_EQ(bk4819_ctcss_word_dhz(885, BK4819_XTAL_FAMILY_26), 1827);  /* 1827.4 */
    CHECK_EQ(bk4819_ctcss_word_dhz(670, BK4819_XTAL_FAMILY_26), 1383);  /* 1383.4 */
    CHECK_EQ(bk4819_ctcss_word_dhz(2541, BK4819_XTAL_FAMILY_26), 5247); /* 5247.0 */
    /* tail-detect word for 55 Hz is the documented constant 462 (C016) */
    CHECK_EQ(bk4819_ctcss_tail_detect_word(55, BK4819_XTAL_FAMILY_26), 462);
    /* counts back to 0.1 Hz: counts * 0.484289 (C049), snapped to the standard list */
    CHECK_EQ(bk4819_ctcss_counts_to_dhz(1827), 885);
    /* R1-05: the REG_68 field is 13 bits; a full 16-bit input must not overflow uint32. */
    CHECK_EQ(bk4819_ctcss_counts_to_dhz(0xFFFFu), bk4819_ctcss_counts_to_dhz(0x1FFFu));
    CHECK_EQ(bk4819_ctcss_snap_dhz(887), 885);
    CHECK_EQ(bk4819_ctcss_snap_dhz(1000), 1000);
    CHECK_EQ(bk4819_ctcss_tones_dhz[0], 670);
    CHECK_EQ(bk4819_ctcss_tones_dhz[BK4819_CTCSS_TONE_COUNT - 1], 2541);
    {
        size_t i;
        int sorted = 1;
        for (i = 1; i < BK4819_CTCSS_TONE_COUNT; i++) {
            sorted &= bk4819_ctcss_tones_dhz[i] > bk4819_ctcss_tones_dhz[i - 1];
        }
        CHECK(sorted);
    }
}

/* features/cdcss.md: 23-bit word = Golay(0x800 | code9), inverted = complement of 23 bits */
static void test_dcs(void) {
    uint16_t c9 = 0xFFFF;

    CHECK_EQ(bk4819_dcs_code9_from_octal(23), 19); /* 0o023 */
    CHECK_EQ(bk4819_dcs_code9_from_octal(754), 492);
    CHECK_EQ(bk4819_dcs_code9_from_octal(0), 0);
    CHECK_EQ(bk4819_dcs_code9_from_octal(8), 0xFFFF); /* digit > 7 */
    CHECK_EQ(bk4819_dcs_code9_from_octal(189), 0xFFFF);

    CHECK_EQ(bk4819_dcs_codeword(19, false), 0x763813);
    CHECK_EQ(bk4819_dcs_codeword(19, true), 0x763813 ^ 0x7FFFFF);
    CHECK_EQ(bk4819_dcs_codeword(19, true), 0x09C7EC);
    /* data field (bits 11:0) is 0x800 | code9 */
    CHECK_EQ(bk4819_dcs_codeword(492, false) & 0xFFF, 0x800 | 492);
    CHECK_EQ(bk4819_dcs_codeword(0, false) & 0xFFF, 0x800);

    /* decode: the exact word, an inverted word is not a standard (non-inverted) one, and every
     * rotation of a valid word is found again (scan readback is not phase aligned) */
    CHECK(bk4819_dcs_decode_word(0x763813u, &c9));
    CHECK_EQ(c9, 19);
    {
        uint32_t w = bk4819_dcs_codeword(bk4819_dcs_code9_from_octal(754), false);
        unsigned r;
        int all = 1;
        for (r = 0; r < 23; r++) {
            uint32_t rot = ((w << r) | (w >> (23u - r))) & 0x7FFFFFu;
            c9 = 0;
            all &= bk4819_dcs_decode_word(rot, &c9) && c9 == 492;
        }
        CHECK(all);
    }
    CHECK(!bk4819_dcs_decode_word(0x000000u, &c9));
    CHECK(!bk4819_dcs_decode_word(0x7FFFFFu, &c9));
}

/* features/rssi-noise-glitch.md: dBm = raw / 2 - 160 (C042) */
static void test_dbm(void) {
    CHECK_EQ(bk4819_rssi_to_dbm_x2(320), 0);
    CHECK_EQ(bk4819_rssi_to_dbm_x2(0), -320);
    CHECK_EQ(bk4819_rssi_to_dbm_x2(201), -119); /* -59.5 dBm */
    CHECK_EQ(bk4819_rssi_to_dbm(200), -60);
    CHECK_EQ(bk4819_rssi_to_dbm(201), -60); /* floor of raw / 2 */
    CHECK_EQ(bk4819_rssi_to_dbm(0), -160);
    CHECK_EQ(bk4819_rssi_to_dbm(511), 95);
    CHECK_EQ(bk4819_dbm_x2_to_rssi(-200), 120);
    CHECK_EQ(bk4819_dbm_x2_to_rssi(bk4819_rssi_to_dbm_x2(300)), 300);
    CHECK_EQ(bk4819_dbm_x2_to_rssi(-1000), 0);  /* clamps at the register range */
    CHECK_EQ(bk4819_dbm_x2_to_rssi(1000), 511); /* 9-bit field */
}

/* features/agc.md (AM fix): target -89 dBm, averaging, hold 30 ticks, 43-entry table */
static void test_am_fix(void) {
    bk4819_am_fix_t st;
    unsigned i;
    uint16_t w;

    bk4819_am_fix_reset(&st);
    CHECK_EQ(st.index, 0);
    CHECK_EQ(st.prev_rssi, 0);
    CHECK_EQ(st.hold, 0);

    /* strong signal (raw 200 = -60 dBm): leaves the stock word and picks the entry below */
    w = bk4819_am_fix_step(&st, 200);
    CHECK_EQ(st.index, 1);
    CHECK_EQ(w, 0x0000);
    CHECK_EQ(st.prev_rssi, 200);
    CHECK_EQ(st.hold, 29);

    /* weak signal (raw 100): the gain holds for the hold time, then steps up one entry per tick */
    st.prev_rssi = 0;
    for (i = 0; i < 28; i++) {
        st.prev_rssi = 0;
        (void)bk4819_am_fix_step(&st, 100);
    }
    CHECK_EQ(st.index, 1);
    CHECK_EQ(st.hold, 1);
    st.prev_rssi = 0;
    w = bk4819_am_fix_step(&st, 100);
    CHECK_EQ(st.index, 2);
    CHECK_EQ(w, 0x0008);
    CHECK_EQ(st.hold, 0);
    for (i = 0; i < 100; i++) {
        st.prev_rssi = 0;
        (void)bk4819_am_fix_step(&st, 100);
    }
    CHECK_EQ(st.index, 42); /* saturates at the last of 43 entries */
    st.prev_rssi = 0;
    CHECK_EQ(bk4819_am_fix_step(&st, 100), 0x03FF);
}

/* features/tx-power.md */
static void test_pa(void) {
    CHECK_EQ(bk4819_pa_gain_for_word(27999999u), 0x08); /* below 280 MHz */
    CHECK_EQ(bk4819_pa_gain_for_word(28000000u), 0x22);
    CHECK_EQ(bk4819_pa_word(0x80, 0x22), 0x80A2); /* bias << 8 | 0x80 | gain */
    CHECK_EQ(bk4819_pa_word(0, 0), 0x0080);
    /* NOVEL plain piecewise-linear bias interpolation */
    CHECK_EQ(bk4819_pa_bias_interpolate(100, 100, 200, 300, 10, 20, 60), 10);
    CHECK_EQ(bk4819_pa_bias_interpolate(50, 100, 200, 300, 10, 20, 60), 10);
    CHECK_EQ(bk4819_pa_bias_interpolate(150, 100, 200, 300, 10, 20, 60), 15);
    CHECK_EQ(bk4819_pa_bias_interpolate(200, 100, 200, 300, 10, 20, 60), 20);
    CHECK_EQ(bk4819_pa_bias_interpolate(250, 100, 200, 300, 10, 20, 60), 40);
    CHECK_EQ(bk4819_pa_bias_interpolate(300, 100, 200, 300, 10, 20, 60), 60);
    CHECK_EQ(bk4819_pa_bias_interpolate(999, 100, 200, 300, 10, 20, 60), 60);
}

/* misc words that appear in several vectors */
static void test_misc_words(void) {
    CHECK_EQ(bk4819_af_route_word(BK4819_AF_MUTE), 0x6040);
    CHECK_EQ(bk4819_af_route_word(BK4819_AF_FM), 0x6140);
    CHECK_EQ(bk4819_af_route_word(BK4819_AF_BYPASS), 0x6940);
    CHECK_EQ(bk4819_reg43_word(3, 2, 0, 2, false), 0x3428);
    CHECK_EQ(bk4819_reg43_for_step(1250), 0x7F08);
    CHECK_EQ(bk4819_five_tone_word(0), 6195);
    CHECK_EQ(bk4819_five_tone_word(14), 5111);
    CHECK_EQ(bk4819_dtmf_code_to_char(5), '5');
    CHECK_EQ(bk4819_dtmf_code_to_char(10), 'A');
    CHECK_EQ(bk4819_irq_rx_mask(true, false, false, false), 0x04CC);
    CHECK_EQ(bk4819_irq_rx_mask(false, true, true, true), 0x0F3C);
    CHECK_EQ(bk4819_afc_offset_hz(3), 10);
    CHECK_EQ(bk4819_afc_offset_hz(-3), -10);
    CHECK_EQ(bk4819_band_threshold_from_vco_hz(2 * 1000 * 1000 * 1000u) > 0, 1);
}

/* Register-log equality of bit-bang and transaction mode for every init profile. */
static int run_profile(mock_t *m, bk4819_init_profile_t p) {
    bk4819_t d;
    bk4819_ctx_init(&d, &m->hal);
    return bk4819_init_profile(&d, p);
}

static void test_init_pin_vs_xfer(void) {
    static const bk4819_init_profile_t profiles[] = {BK4819_INIT_K5, BK4819_INIT_BEKEN,
                                                     BK4819_INIT_NICFW, BK4819_INIT_RT470X};
    static mock_t mx, mp; /* large: keep off the stack */
    size_t p, i;

    for (p = 0; p < sizeof profiles / sizeof profiles[0]; p++) {
        mock_init_xfer(&mx);
        mock_init_pins(&mp);
        CHECK_EQ(run_profile(&mx, profiles[p]), BK48XX_OK);
        CHECK_EQ(run_profile(&mp, profiles[p]), BK48XX_OK);
        CHECK(mx.nwrites > 10u);
        CHECK_EQ(mp.nwrites, mx.nwrites);
        CHECK_EQ(mp.nreads_log, mx.nreads_log);
        for (i = 0; i < mx.nwrites && i < mp.nwrites; i++) {
            CHECK_EQ(mp.wlog[i].reg, mx.wlog[i].reg);
            CHECK_EQ(mp.wlog[i].val, mx.wlog[i].val);
        }
        /* every bit-banged access is a decoded 24-clock frame with no protocol violation */
        CHECK_EQ(mp.frames, mp.nwrites + mp.nreads_log);
        CHECK_EQ(mp.violations, 0);
        if (mp.violations != 0u) {
            printf("  profile %zu: first violation: %s\n", p, mp.viol_msg[0]);
        }
        CHECK(mp.delay_us_total >= mx.delay_us_total); /* bit-bang adds phase delays */
        CHECK_EQ(memcmp(mp.regs, mx.regs, sizeof mp.regs), 0);
    }
}

/* Read-modify-write path: same register effects in both modes. */
static void test_rmw_pin_vs_xfer(void) {
    static mock_t mx, mp;
    bk4819_t dx, dp;
    mock_init_xfer(&mx);
    mock_init_pins(&mp);
    mx.regs[0x47] = mp.regs[0x47] = 0x6140;
    mx.regs[0x7E] = mp.regs[0x7E] = 0x302E;
    bk4819_ctx_init(&dx, &mx.hal);
    bk4819_ctx_init(&dp, &mp.hal);
    CHECK_EQ(bk4819_enter_bypass(&dx), BK48XX_OK);
    CHECK_EQ(bk4819_enter_bypass(&dp), BK48XX_OK);
    CHECK_EQ(mx.regs[0x47], 0x6943);
    CHECK_EQ(mp.regs[0x47], mx.regs[0x47]);
    CHECK_EQ(mp.regs[0x7E], mx.regs[0x7E]);
    CHECK_EQ(mp.violations, 0);
    CHECK_EQ(bk4819_set_crystal_trim(&dp, 2000), BK48XX_EINVAL);
}

int main(void) {
    test_frequency_words();
    test_crystal_trim();
    test_tone_words();
    test_dcs();
    test_dbm();
    test_am_fix();
    test_pa();
    test_misc_words();
    test_init_pin_vs_xfer();
    test_rmw_pin_vs_xfer();
    return TEST_RESULT("test_bk4819_units");
}
