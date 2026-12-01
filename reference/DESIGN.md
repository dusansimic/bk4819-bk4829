# Reference driver design

Specification for the clean-room C99 reference drivers in this directory. The drivers are
written from the knowledge base in [`docs/`](../docs/) and this file only. No third-party
source code is read while writing them (see [Clean-room process](#clean-room-process)).

## Goals

- One driver per chip: `src/bk4819.c` and `src/bk4829.c`, with public headers
  `include/bk4819.h`, `include/bk4829.h` and register definitions
  `include/bk4819_regs.h`, `include/bk4829_regs.h`.
- MCU-agnostic: all hardware access goes through the HAL in `include/bk48xx_hal.h`.
- C99, freestanding-friendly: only `<stdint.h>`, `<stdbool.h>`, `<stddef.h>`. No heap,
  no global or static mutable state, no floating point in the drivers (integer math with
  documented rounding), no `printf`.
- Builds clean with `-std=c99 -Wall -Wextra -Werror -pedantic` on the host (gcc) and with
  `arm-none-eabi-gcc -mcpu=cortex-m0plus -mthumb -Os` (the UV-K5 DP32G030 and UV-K1
  PY32F071 are Cortex-M0+).
- Every public function documents, in its header comment, the KB pages it is built from
  and the confidence of the underlying facts (`DS`, `MULTI`, `SINGLE`, `INFER`, `NOVEL`).

## HAL (`include/bk48xx_hal.h`)

The application fills a `bk48xx_hal_t` and passes it to the driver. Two levels; the driver
uses the transaction level when `xfer` is non-NULL, otherwise bit-bangs with the pin level.

```c
typedef struct bk48xx_hal {
    void *user;                       /* passed back to every callback */

    /* Transaction level (hardware SPI, DMA, simulators). Optional.
     * Performs one complete register access: for writes, sends *data to reg;
     * for reads, stores the 16-bit register value in *data.
     * Returns 0 on success, negative on bus error. */
    int  (*xfer)(void *user, uint8_t reg, uint16_t *data, bool read);

    /* Pin level (bit-bang). Required when xfer == NULL. */
    void (*scn_set)(void *user, bool level);   /* chip select, active low */
    void (*scl_set)(void *user, bool level);
    void (*sda_set)(void *user, bool level);
    bool (*sda_get)(void *user);
    void (*sda_dir)(void *user, bool output);  /* true = MCU drives SDA */

    /* Required in both modes (settling delays in sequences). */
    void (*delay_us)(void *user, uint32_t us);
} bk48xx_hal_t;
```

The bit-level framing (address byte, read/write flag, bit order, clock edges, minimum
timings, SDA turnaround) is implemented once in `src/bk48xx_bus.c` from
[`docs/common/serial-bus.md`](../docs/common/serial-bus.md). If the KB shows the chips
differ at bus level, the bus layer takes a chip parameter.

## Driver context

```c
typedef struct bk4819 {
    const bk48xx_hal_t *hal;
    /* driver-owned state only: shadow copies of registers that the KB says must be
     * cached (write-only or read-modify-write hazards), current mode, etc. */
} bk4819_t;
```

The application owns the storage (stack, static, or inside its own struct). Several chips on
one bus (e.g. dual-chip radios) = several contexts with separate HALs (separate SCN).

## API shape

- Prefix `bk4819_` / `bk4829_`. First parameter is the context pointer.
- Return `int` status where a bus error is possible (`0` ok, negative `BK48XX_E*` codes from
  `bk48xx_hal.h`); pure computations (e.g. CTCSS word from frequency) are separate
  `static inline` or plain functions with no bus access, so they can be unit tested.
- Units in names: `_hz`, `_dhz` (0.1 Hz), `_db`, `_dbm_x2`, `_ms`, `_us`.
- Raw access always available: `bk4819_read_reg`, `bk4819_write_reg`, `bk4819_modify_reg`
  (mask + value).
- Feature coverage: one or more functions for every feature page in
  `docs/<chip>/features/` and every sequence in `docs/<chip>/sequences/`. A feature with no
  KB procedure but with vendor-documented registers gets a `NOVEL` implementation built
  from the register descriptions, marked with `/* NOVEL: <reason> */` in the code and
  listed in `PROVENANCE.md`.
- Golden vector `op` names in `docs/*/sequences/*.md` are the canonical operation names;
  the driver provides a function named `<prefix>_<op>` for each, or `tests/` maps the op
  to the equivalent call (documented in the test).

## Tests (`tests/`)

- Host tests with CMake + CTest.
- `mock_bus`: transaction-level mock with a 128-entry register model, write log, scripted
  read values; and a pin-level mock that decodes the bit-bang waveform back into register
  accesses (tests `bk48xx_bus.c` against `docs/common/serial-bus.md`).
- Golden vectors: generated from `docs/*/sequences/*.md` (`mise run ref:golden`, JSON in
  `tests/golden/`) and converted to C tables at build time or committed as generated
  sources; each vector calls the op and compares the write log. A vector the driver
  deliberately does not follow (e.g. a `CONFLICT` resolved the other way) is listed with
  the reason in the test, never silently skipped.

## Clean-room process

1. Team A (knowledge-base workers) read sources and wrote facts with citations in `docs/`.
2. Team B (driver workers) read only `docs/`, this file and their own code. They do not
   open `.cache/`, source URLs, or any third-party driver.
3. `PROVENANCE.md` maps each public function to the KB pages used and, through those
   pages, to source ids.
4. Phase 5 runs a similarity audit of `reference/` against the cached third-party code.

## Per-MCU notes

[`MCU-NOTES.md`](MCU-NOTES.md): bit-bang vs hardware half-duplex SPI, DMA bursts for init,
GPIO set/reset registers, minimum delays, interrupt pin handling, for the MCUs seen in
[`docs/radios.md`](../docs/radios.md).
