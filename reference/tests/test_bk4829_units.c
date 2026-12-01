/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/* BK4829 pure helpers (words, scales, limits) and xfer-vs-bit-bang equivalence. */
#include <stdio.h>
#include <string.h>

#include "bk4829.h"
#include "mock_bus.h"
#include "test.h"

static void test_frequency(void) {
    mock_t m;
    bk4829_t dev;

    CHECK_EQ(bk4829_freq_to_word(145500000u), 14550000u); /* 10 Hz units; vector 0xDE03F0 */
    CHECK_EQ(bk4829_freq_to_word(18000000u), 1800000u);
    CHECK(bk4829_freq_valid(BK4829_FREQ_LOW_MIN_HZ));
    CHECK(bk4829_freq_valid(BK4829_FREQ_LOW_MAX_HZ));
    CHECK(bk4829_freq_valid(BK4829_FREQ_HIGH_MIN_HZ));
    CHECK(bk4829_freq_valid(BK4829_FREQ_HIGH_MAX_HZ));
    CHECK(!bk4829_freq_valid(BK4829_FREQ_LOW_MIN_HZ - 1u));
    CHECK(!bk4829_freq_valid(BK4829_FREQ_LOW_MAX_HZ + 1u));
    CHECK(!bk4829_freq_valid(BK4829_FREQ_HIGH_MIN_HZ - 1u));
    CHECK(!bk4829_freq_valid(BK4829_FREQ_HIGH_MAX_HZ + 1u));

    mock_init_xfer(&m);
    CHECK_EQ(bk4829_attach(&dev, &m.hal), BK48XX_OK);
    CHECK_EQ(bk4829_set_frequency(&dev, 17999999u), BK48XX_EINVAL);
    CHECK_EQ(bk4829_set_frequency(&dev, 600000000u), BK48XX_EINVAL); /* 580-760 MHz gap */
    CHECK_EQ(bk4829_set_frequency(&dev, 1160000001u), BK48XX_EINVAL);
    CHECK_EQ(m.nwrites, 0); /* nothing written on rejected frequencies */
    CHECK_EQ(bk4829_set_frequency_unchecked(&dev, 600000000u), BK48XX_OK);
    CHECK_EQ(m.nwrites, 2);
    CHECK_EQ(m.regs[0x38], 60000000u & 0xFFFFu);
    CHECK_EQ(m.regs[0x39], 60000000u >> 16);
    CHECK_EQ(bk4829_set_frequency(&dev, 145500000u), BK48XX_OK);
    CHECK_EQ(m.regs[0x38], 0x03F0);
    CHECK_EQ(m.regs[0x39], 0x00DE);

    CHECK_EQ(bk4829_xtal_trim_word(0), 0x5880);
    CHECK_EQ(bk4829_xtal_trim_word(-1), 0x587F);
    CHECK_EQ(bk4829_xtal_trim_word(1), 0x5881);
}

static void test_tone_words(void) {
    CHECK_EQ(bk4829_tone_word(1000u), 10324); /* DS example */
    CHECK_EQ(bk4829_tone_word(1200u), 12389);
    CHECK_EQ(bk4829_tone_word(2400u), 24779);
    CHECK_EQ(bk4829_tone_word(3300u), 34071);
    CHECK_EQ(bk4829_tone_word(1750u), 18068); /* rounded; the K10 Pro vector truncates to 18067 */
    CHECK_EQ(bk4829_tone_word_dhz(17500u), bk4829_tone_word(1750u));
    CHECK_EQ(bk4829_fsk_baud_word(1200), 0x3065);
    CHECK_EQ(bk4829_fsk_baud_word(2400), 0x60CB);
    CHECK_EQ(bk4829_fsk_length_word(2040), 0xF7E0);
    CHECK_EQ(bk4829_fsk_length_word(72), 0x4700);
    CHECK_EQ(bk4829_fsk_length_word(1), 0); /* N - 1 = 0 is a valid one-byte frame (R1-04) */
    CHECK_EQ(bk4829_fsk_length_word(2048), 0xFFE0);
    CHECK_EQ(bk4829_fsk_length_word(0), 0xFFFF);
    CHECK_EQ(bk4829_fsk_length_word(2049), 0xFFFF);
    /* R1-03: words saturate instead of wrapping (7000 Hz * 10.32444 = 72271 > 0xFFFF). */
    CHECK_EQ(bk4829_tone_word(7000u), 0xFFFF);
    CHECK_EQ(bk4829_tone_word(65535u), 0xFFFF);
    CHECK_EQ(bk4829_tone_word_dhz(70000u), 0xFFFF);
    CHECK_EQ(bk4829_fsk_baud_word(65535u), 0xFFFF);
    CHECK_EQ(bk4829_ctc1_word(65000u), 0xFFFF);
    CHECK_EQ(bk4829_scrambler_word(2599), 0);
    CHECK_EQ(bk4829_scrambler_word(3501), 0);
    CHECK(bk4829_scrambler_word(3000) != 0);
}

static void test_ctcss_dcs(void) {
    CHECK_EQ(bk4829_ctc1_word(885), 1827); /* 88.5 Hz */
    CHECK_EQ(bk4829_ctc2_word(550), 462);  /* 25391 / 55 rounded (C016) */
    CHECK_EQ(bk4829_ctcss_nearest_dhz(886), 885);
    CHECK_EQ(bk4829_ctcss_nearest_dhz(1000), 1000);
    CHECK_EQ(bk4829_dcs_word(23), 0x763813u); /* code 023 */
    CHECK_EQ(bk4829_dcs_word(89), 0u);        /* not an octal number */
    CHECK_EQ(bk4829_dcs_word(1000), 0u);      /* above 777 */
    CHECK(bk4829_dcs_code_is_standard(23));
    CHECK(!bk4829_dcs_code_is_standard(24));
    /* C049: both scale constants decode the K1 / vendor readouts of 88.5 Hz. */
    CHECK_EQ(bk4829_ctcss_scan_to_dhz(1803, BK4829_CTCSS_SCAN_SCALE_BENCH), 885);
    CHECK_EQ(bk4829_ctcss_scan_to_dhz(1827, BK4829_CTCSS_SCAN_SCALE_VENDOR), 885);
    CHECK(bk4829_ctcss_scan_to_dhz(1827, BK4829_CTCSS_SCAN_SCALE_BENCH) !=
          bk4829_ctcss_scan_to_dhz(1827, BK4829_CTCSS_SCAN_SCALE_VENDOR));
}

static void test_levels(void) {
    uint16_t r1 = 0, r2 = 0;
    CHECK_EQ(bk4829_rssi_to_dbm_x2(80), -240); /* raw - 320 */
    CHECK_EQ(bk4829_rssi_to_dbm(80), -120);    /* (raw >> 1) - 160 */
    CHECK_EQ(bk4829_rssi_to_dbm(81), -120);    /* rounded toward minus infinity */
    CHECK_EQ(bk4829_rssi_to_dbm(320), 0);
    CHECK_EQ(bk4829_pa_gain_for_hz(279999999u), 0x08);
    CHECK_EQ(bk4829_pa_gain_for_hz(280000000u), 0x22);
    CHECK_EQ(bk4829_afc_offset_hz(0), 0);
    CHECK_EQ(bk4829_af_gain2_db_x2(56), 0);
    CHECK_EQ(bk4829_af_gain2_db_x2(0), -56); /* -28 dB */
    CHECK_EQ(bk4829_mic_word(0xE900u, 63), 0xE93F);
    CHECK((bk4829_reg24_word(0x0F, true, 3) & 0x0010u) != 0u); /* DTMF mode bit */
    CHECK_EQ(bk4829_dtmf_code('5'), 5);
    CHECK_EQ(bk4829_dtmf_code('#'), 15);
    CHECK_EQ(bk4829_dtmf_code('E'), -1);
    CHECK(bk4829_dtmf_freqs(5, &r1, &r2));
    CHECK_EQ(r1, 770);
    CHECK_EQ(r2, 1336);
    CHECK(!bk4829_dtmf_freqs(16, &r1, &r2));
}

static void test_arg_errors(void) {
    mock_t m;
    bk4829_t dev;
    mock_init_xfer(&m);
    (void)bk4829_attach(&dev, &m.hal);
    CHECK_EQ(bk4829_attach(NULL, &m.hal), BK48XX_EINVAL);
    CHECK_EQ(bk4829_fsk_configure(&dev, NULL), BK48XX_EINVAL);
    /* R1-04: a one-byte frame is accepted (REG_5D length field 0), zero and 2049 are not. */
    {
        bk4829_fsk_cfg_t cfg;
        bk4829_fsk_cfg_aircopy(&cfg, 1u);
        CHECK_EQ(bk4829_fsk_configure(&dev, &cfg), BK48XX_OK);
        CHECK_EQ(m.regs[0x5D], 0x0000);
        bk4829_fsk_cfg_aircopy(&cfg, 0u);
        CHECK_EQ(bk4829_fsk_configure(&dev, &cfg), BK48XX_EINVAL);
        bk4829_fsk_cfg_aircopy(&cfg, 2049u);
        CHECK_EQ(bk4829_fsk_configure(&dev, &cfg), BK48XX_EINVAL);
    }
    /* R1-03: an out-of-range CTCSS frequency must not wrap into a valid word. */
    CHECK_EQ(bk4829_ctcss_rx(&dev, 65000u, 0x20u), BK48XX_EINVAL);
    CHECK_EQ(bk4829_ctcss_tx(&dev, 65000u, 0x20u), BK48XX_EINVAL);
    m.xfer_fail = -1;
    CHECK_EQ(bk4829_set_frequency(&dev, 145500000u), BK48XX_EBUS);
    CHECK_EQ(bk4829_reset(&dev), BK48XX_EBUS);
}

/* Run the same operation over xfer and over the bit-banged bus: identical write logs and
 * register contents, and no protocol violation. */
typedef int (*op_fn)(bk4829_t *dev);

static void compare_modes(const char *what, op_fn op) {
    static mock_t mx, mp; /* large; test code only */
    bk4829_t dx, dp;
    size_t i;
    int rx, rp;

    mock_init_xfer(&mx);
    mock_init_pins(&mp);
    (void)bk4829_attach(&dx, &mx.hal);
    (void)bk4829_attach(&dp, &mp.hal);
    rx = op(&dx);
    rp = op(&dp);
    CHECK_EQ(rx, rp);
    CHECK_EQ(mx.nwrites, mp.nwrites);
    CHECK(mx.nwrites > 0u);
    for (i = 0; i < mx.nwrites && i < mp.nwrites && i < MOCK_LOG_MAX; i++) {
        if (mx.wlog[i].reg != mp.wlog[i].reg || mx.wlog[i].val != mp.wlog[i].val) {
            printf("  %s: write #%zu differs: xfer %02X=%04X, pins %02X=%04X\n", what, i,
                   mx.wlog[i].reg, mx.wlog[i].val, mp.wlog[i].reg, mp.wlog[i].val);
            CHECK(0);
            break;
        }
    }
    CHECK(memcmp(mx.regs, mp.regs, sizeof mx.regs) == 0);
    CHECK_EQ(mx.nreads_log, mp.nreads_log);
    CHECK_EQ(mp.violations, 0);
    if (mp.violations != 0u) {
        printf("  %s: pin mock violation: %s\n", what, mp.viol_msg[0]);
    }
    CHECK(mp.delay_us_total >= mx.delay_us_total); /* bit-bang only adds delays */
}

static int op_init_k1(bk4829_t *d) {
    return bk4829_init(d, BK4829_INIT_K1);
}
static int op_init_rt950(bk4829_t *d) {
    return bk4829_init(d, BK4829_INIT_RT950);
}
static int op_tune(bk4829_t *d) {
    return bk4829_tune_rx(d, 145500000u, BK4829_RX_K1);
}
static int op_key(bk4829_t *d) {
    return bk4829_tx_key_up(d, 446000000u, true, 0xE93Fu);
}

int main(void) {
    test_frequency();
    test_tone_words();
    test_ctcss_dcs();
    test_levels();
    test_arg_errors();
    compare_modes("init K1", op_init_k1);
    compare_modes("init RT950", op_init_rt950);
    compare_modes("tune_rx", op_tune);
    compare_modes("tx_key_up", op_key);
    return TEST_RESULT("test_bk4829_units");
}
