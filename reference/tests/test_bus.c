/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/* Bus layer tests: bit-bang framing checked by the pin-level mock decoder, plus xfer path. */
#include <stdio.h>

#include "bk48xx_bus.h"
#include "mock_bus.h"
#include "test.h"

static const struct {
    uint8_t reg;
    uint16_t val;
} cases[] = {
    {0x00, 0x0000}, {0x00, 0xFFFF}, {0x3F, 0x1234}, {0x7F, 0x8001},
    {0x30, 0xC3FA}, {0x51, 0xAAAA}, {0x68, 0x5555}, {0x01, 0x0001},
};
#define NCASES (sizeof cases / sizeof cases[0])

static void test_pin_roundtrip(void) {
    mock_t m;
    size_t i;
    mock_init_pins(&m);
    for (i = 0; i < NCASES; i++) {
        uint16_t got = 0;
        CHECK_EQ(bk48xx_bus_write(&m.hal, cases[i].reg, cases[i].val), BK48XX_OK);
        CHECK_EQ(m.regs[cases[i].reg], cases[i].val);
        CHECK_EQ(bk48xx_bus_read(&m.hal, cases[i].reg, &got), BK48XX_OK);
        CHECK_EQ(got, cases[i].val);
    }
    CHECK_EQ(m.nwrites, NCASES);
    CHECK_EQ(m.nreads_log, NCASES);
    CHECK_EQ(m.frames, 2 * NCASES);
    CHECK_EQ(m.violations, 0);
    if (m.violations != 0u) {
        printf("  first violation: %s\n", m.viol_msg[0]);
    }
    CHECK(m.delay_us_total > 0u);
}

static void test_pin_write_log_order(void) {
    mock_t m;
    static const mock_rw_t exp[] = {{0x3F, 0x0001}, {0x30, 0xBEEF}, {0x3F, 0x0002}};
    mock_init_pins(&m);
    CHECK_EQ(bk48xx_bus_write(&m.hal, 0x3F, 0x0001), BK48XX_OK);
    CHECK_EQ(bk48xx_bus_write(&m.hal, 0x30, 0xBEEF), BK48XX_OK);
    CHECK_EQ(bk48xx_bus_write(&m.hal, 0x3F, 0x0002), BK48XX_OK);
    CHECK(mock_wlog_equals(&m, exp, 3));
    CHECK_EQ(m.violations, 0);
}

static void test_pin_scripted_read(void) {
    mock_t m;
    uint16_t v = 0;
    mock_init_pins(&m);
    m.regs[0x65] = 0x1111;
    mock_script_read(&m, 0x65, 0xABCD);
    CHECK_EQ(bk48xx_bus_read(&m.hal, 0x65, &v), BK48XX_OK);
    CHECK_EQ(v, 0xABCD);
    CHECK_EQ(bk48xx_bus_read(&m.hal, 0x65, &v), BK48XX_OK);
    CHECK_EQ(v, 0x1111); /* queue empty: falls back to the model */
    CHECK_EQ(m.violations, 0);
}

static void test_reg_mask(void) {
    mock_t m;
    uint16_t v = 0;
    mock_init_pins(&m);
    CHECK_EQ(bk48xx_bus_write(&m.hal, 0xBF, 0x4242), BK48XX_OK); /* bit 7 ignored */
    CHECK_EQ(m.regs[0x3F], 0x4242);
    CHECK_EQ(bk48xx_bus_read(&m.hal, 0xBF, &v), BK48XX_OK);
    CHECK_EQ(v, 0x4242);
    CHECK_EQ(m.violations, 0);
}

static void test_xfer_path(void) {
    mock_t m;
    uint16_t v = 0;
    mock_init_xfer(&m);
    CHECK_EQ(bk48xx_bus_write(&m.hal, 0x30, 0xC3FA), BK48XX_OK);
    CHECK_EQ(bk48xx_bus_read(&m.hal, 0x30, &v), BK48XX_OK);
    CHECK_EQ(v, 0xC3FA);
    CHECK_EQ(m.n_write_calls, 1);
    CHECK_EQ(m.n_read_calls, 1);
    m.xfer_fail = -7;
    CHECK_EQ(bk48xx_bus_write(&m.hal, 0x30, 1), BK48XX_EBUS);
    CHECK_EQ(bk48xx_bus_read(&m.hal, 0x30, &v), BK48XX_EBUS);
}

static void test_bad_args(void) {
    mock_t m;
    uint16_t v;
    bk48xx_hal_t bare = {0};
    mock_init_pins(&m);
    CHECK_EQ(bk48xx_bus_write(NULL, 0, 0), BK48XX_EINVAL);
    CHECK_EQ(bk48xx_bus_read(&m.hal, 0, NULL), BK48XX_EINVAL);
    CHECK_EQ(bk48xx_bus_write(&bare, 0, 0), BK48XX_EINVAL); /* no xfer, no pins */
    CHECK_EQ(bk48xx_bus_read(&bare, 0, &v), BK48XX_EINVAL);
}

int main(void) {
    test_pin_roundtrip();
    test_pin_write_log_order();
    test_pin_scripted_read();
    test_reg_mask();
    test_xfer_path();
    test_bad_args();
    return TEST_RESULT("test_bus");
}
