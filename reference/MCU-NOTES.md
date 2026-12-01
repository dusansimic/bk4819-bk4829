# Per-MCU optimisation notes for the reference drivers

Scope: how to fit `reference/src/bk48xx_bus.c`, `bk4819.c` and `bk4829.c` to real MCUs. Chip
facts cite the knowledge base (KB). MCU facts come from general knowledge of the vendors'
reference manuals (named per section) and are not verified against a specific part number;
anything labelled **(speculative)** is untested advice. Nothing here changes the drivers.

## 1. Bus layer

### 1.1 Cost of one bit-banged access (counted from `bk48xx_bus.c`)

Every pin operation is an indirect call through `bk48xx_hal_t`; every phase is a `delay_us`
call (default `BK48XX_BUS_PHASE_US` = 1).

| Access | HAL pin callbacks | `delay_us` calls | Min. time at 1 us phase |
|---|---|---|---|
| write (`begin` + 24 bits + `end`) | 80 (4 + 24x3 + 4) | 52 (2 + 24x2 + 2) | ~52 us + call overhead |
| read (`begin` + 8 bits + turnaround + 16 sampled bits + `end`) | 113 | 53 | ~53 us + call overhead |

Call overhead (speculative estimate): 10-20 cycles per indirect call on a Cortex-M0+, i.e.
about 0.2-0.4 us at 48 MHz, so 80 callbacks add roughly 20-30 us. A realistic write is
75-80 us (about 13 k writes/s), a read 80-90 us. The 34-write K5 init is therefore about
3 ms of bus time; this is small next to the init's own settling delays (section 3).

KB timing minimums (see docs/common/serial-bus.md, "Clocking and level conventions"): SCK
high/low >= 25 ns, SDATA setup >= 20 ns, hold >= 10 ns, SCK up to 8 MHz, read turnaround
tNXT >= 1 us after the last address-bit falling edge, chip output valid tCDV 2-25 ns. At any
MCU clock the datasheet limits are met by a wide margin; the limit is the MCU, not the chip:

| MCU clock | 1 GPIO write (about 2-4 cycles direct, 10+ via callback) | Meaning |
|---|---|---|
| 48 MHz (DP32G030, PY32F071) | 21 ns per cycle; a direct store is under 100 ns | tight bit-bang can reach ~2-4 MHz; the 1 us tNXT is the only hard wait |
| 108-120 MHz (AT32F4xx) | 8-9 ns per cycle, but the GPIO bus is often at half or quarter core speed (AHB/APB) | GPIO toggle ~20-40 ns; stay above 25 ns by construction, add a NOP if needed |
| 240 MHz (ESP32-S3) | GPIO via the IO matrix, 40-80 ns per write | still fine; use the fast `GPIO_OUT_W1TS` registers |
| 16 MHz (AVR) | 62 ns per cycle, `sbi/cbi` 2 cycles | 125 ns phases possible without delays |

Real boards need margin: the RT-950 Pro SDATA read path was late by ~2.25 us
(docs/common/serial-bus.md, "RT-950 Pro special case"), and K5 boards have 1 kohm series
resistors on SCN/SCK/SDATA (docs/radios.md 2.1) forming an RC with trace capacitance. Do not
go below ~0.5 us per phase without measuring a read-back of REG_00 (0x4819 / 0x4829). Working
firmware in the KB spans 100-500 kHz (docs/common/serial-bus.md, "Timing used in practice").
Default stays at 1 us.

### 1.2 Atomic set/reset instead of read-modify-write

A `scl_set` written as `GPIOx->DATA = (GPIOx->DATA & ~m) | v` is a read-modify-write: slower,
and unsafe if an ISR touches another pin of the same port. Use the single-store set/reset
register where the MCU has one:

| MCU family | Register(s) | Use |
|---|---|---|
| STM32, GD32, AT32, PY32 | `GPIOx->BSRR` (bits 0-15 set, 16-31 reset), or `BSRR`/`BRR` pairs | one 32-bit store: `BSRR = pin` to set, `BSRR = pin << 16` to reset |
| DP32G030 (UV-K5) | GPIO DATA register with set/clear aliases is not assumed here; check the DP32G030 reference manual (speculative: it follows the Cortex-M0 GPIO block in the stock firmware, direct DATA writes in the K5 firmware used by the KB, see docs/common/serial-bus.md MCU notes) | if no BSRR exists, keep the pins of SCN/SCK/SDATA on a port nothing else writes from an ISR |
| ESP32 | `GPIO.out_w1ts` / `out_w1tc` (and `_high` variants for GPIO32+) | single store, no read |
| AVR | `PORTx \|= mask` is `sbi`, atomic for I/O addresses < 0x20; `PINx = mask` toggles | avoid `digitalWrite` (about 50 cycles) |
| RP2040 (Pilot Kit base) | SIO `GPIO_OUT_SET` / `GPIO_OUT_CLR` | single store |

Also mind pin direction for SDATA (`sda_dir`): on STM32-class parts switching `MODER` is a
read-modify-write; place SDATA alone in its 2-bit field and disable interrupts around the
switch, or use open-drain output with the input data register readable at all times (then
`sda_dir(false)` just writes 1, release, with an external pull-up; the board needs the pull-up,
the K5 relies on the chip's push-pull output, so this is **speculative** for K5/K1 and needs a
scope check). DP32G030 additionally needs its pin input-enable bit set for reads
(docs/common/serial-bus.md, MCU-specific notes).

The cheapest software-side gain is to make the HAL callbacks `static inline`-friendly:
compile `bk48xx_bus.c` with the HAL as a compile-time constant (a future `BK48XX_BUS_STATIC_HAL`
option, not implemented) so the 80 indirect calls become 80 store instructions.

### 1.3 Hardware SPI in 3-wire (half-duplex) mode

The frame (docs/common/serial-bus.md, "Frame format") is SCN low, 8 bits `R/W,A6..A0`, then 16
data bits MSB first, 24 clocks, input latched on the SCK rising edge, output changed on the
falling edge, with SCK idle level unspecified (K5 drivers use high idle, others low; both work).
This maps to SPI **mode 0 or mode 3** (CPOL/CPHA = 0,0: capture on rising, shift on falling;
mode 3 = idle high with the same capture edge): configure to capture on the **rising** edge
and shift on the **falling** edge. Use mode 0 first (SCK idle low).

SDATA is one bidirectional line, so the SPI must use its single-wire bidirectional mode:

| MCU family | Support (reference manual) | Notes |
|---|---|---|
| STM32F0/F1/F3/F4/G0/L4 | `SPI_CR1.BIDIMODE=1`, `BIDIOE` selects direction; data on MOSI | direction is flipped by software between the address phase and the data phase on reads |
| AT32F4xx | same SPI block layout (`SPI_CTRL1` bidirectional mode bits) | Artery SPI is STM32-compatible in `BIDIMODE/BIDIOE` terms |
| GD32F1x0/F3x0 | `SPI_CTL0.BDEN/BDOEN` (same meaning) | |
| PY32F0xx / PY32F071 | `SPI_CR1.BIDIMODE/BIDIOE` (STM32-compatible per the Puya reference manual) | UV-K1 pins PB8/PB9/PF9 (docs/radios.md 2.2) are not necessarily SPI-capable pins; **check the alternate function table** before relying on this. Speculative |
| DP32G030 | has an SPI block, but the K5 wiring on PC0/PC1/PC2 is not necessarily on its SPI alternate functions | bit-bang is the proven path (speculative) |
| ESP32 | SPI master supports 3-wire via `SPI_DEVICE_3WIRE` in ESP-IDF, MOSI used as SDIO | use SPI mode 0, `command_bits = 8`, `data bits = 16` |
| AVR (ATmega328) | no bidirectional mode; USI/SPI cannot drive 3-wire half-duplex | bit-bang (AVR is slow anyway) |
| RP2040 | PL022 has no 1-wire mode | use PIO (a ~10 instruction program) or bit-bang. Speculative |

**Write via `xfer`** (the driver's `xfer(user, reg, &data, false)` hook,
docs: reference/DESIGN.md "HAL"):

1. SCN low (GPIO or hardware NSS; hardware NSS auto-toggle is per byte on some parts, so
   drive SCN as a plain GPIO to keep all 24 clocks inside one SCN-low interval).
2. Transmit 3 bytes `reg & 0x7F`, `val >> 8`, `val & 0xFF` (the byte-oriented form in
   docs/common/serial-bus.md, "Frame format"), all MSB first, 8-bit frame size. With 16-bit frame size
   you may send `reg` as one 8-bit word and `val` as one 16-bit word, but STM32-class parts
   cannot change frame size mid-transfer without disabling the peripheral; use 3 bytes.
3. Wait for the BSY flag to clear, then SCN high. The final clock must have been seen by the
   chip before SCN rises (tHSCN >= 10 ns after SCK falling, see serial-bus.md).

**Read via `xfer`:**

1. SCN low, switch to transmit-only (`BIDIOE=1`), send byte `0x80 | reg`, wait for BSY clear.
2. After the last address-bit falling edge the chip drives D15 (docs/common/serial-bus.md, "Read
   sequence"); software must release SDATA **before** the chip drives, but the SPI hardware
   keeps driving the line for part of a bit time after the last clock. Set `BIDIOE=0` the instant
   the transmitter is empty and BSY drops; with bidirectional receive-only mode the first
   clocks start immediately when `BIDIOE` is cleared, so tNXT >= 1 us from the last falling
   edge must be inserted before enabling receive (a 1 us `delay_us`, or about 50 NOPs at 48 MHz).
3. Clock out 16 bits in receive-only mode (read two bytes, or one 16-bit word with the frame
   size set to 16 for the data phase), then SCN high and re-enable `BIDIOE=1` for the next
   access. On STM32-class parts, receive-only mode clocks until the SPI is disabled; the
   usual pattern is to disable SPE right after the last clock (the manual's 3-wire note),
   so use a short critical section or DMA with a counted length.
4. Bus-error return: report a timeout from the BSY wait as negative; the driver turns that
   into `BK48XX_EBUS`.

Expected speed at 1 MHz SCK (conservative; the chip limit is 8 MHz, the board with 1 kohm
series resistors and long traces limits first): 24 us per access plus ~5 us software, about
3x faster than the 1 us bit-bang and with deterministic timing. Do not exceed about 2 MHz
until a read of REG_00 succeeds repeatedly on the actual board, since late data on the
RT-950 Pro was ~2.25 us (see 1.1). A late data line is the dominant risk for fast reads;
sample at the **end** of the SCK high time or use a mode-3 / slower read clock (speculative).

### 1.4 DMA for the init table

`bk4819_init()` writes 34 registers; the BK4829 init tables (`k_init_k1_a/b`, `k_init_rt950_a/b`
in `bk4829.c`) are similar. With hardware SPI, pre-expand the table into a flat byte array of
3 bytes per register and feed it by DMA, but the chip needs SCN to toggle **per register**, so:

- Use one DMA transfer per register (3 bytes) with SCN driven by a transfer-complete
  interrupt (STM32/AT32/GD32 DMA complete flag), or chain via a linked-list DMA where available
  (speculative; M0+ class parts mostly do not have linked lists).
- Better: because each access is only ~25 us at 1 MHz, DMA saves little for a 34-register
  burst (under 1 ms total). Polling the SPI is simpler and enough; DMA only pays off for
  FIFO bulk loading (e.g. 36 FSK words in REG_5F, section 3.4), which are one-register,
  many-word and therefore have a distinct SCN toggle per word anyway.
- **Keep SCN handling outside DMA**: a DMA stream must never run through an SCN rising edge
  by merging two registers into one burst, because the chip latches the data on SCN rising
  and does not auto-increment addresses (see serial-bus.md; no burst mode is documented). Use
  GPIO writes for SCN around each short DMA transfer, or a timer-triggered DMA that writes
  BSRR (speculative).
- Init contains explicit delays (`BK48XX_...` `delay_ms`, bk4819.c line 163 and 211), so a
  single DMA batch would also need splitting at those entries.

## 2. Per-MCU notes

Pins from docs/radios.md. "Class" is the suggested HAL implementation.

| MCU (radios) | Pins used | GPIO speed / registers | Suggested HAL |
|---|---|---|---|
| DP32G030 (UV-K5 V1, K5(8), K6; Cortex-M0, 48 MHz) | SCN PC0, SCL PC1, SDA PC2, 1 kohm series (radios.md 2.1) | direction register + input-enable (IE) bit per pin (docs/common/serial-bus.md MCU notes); inline GPIO stores about 40-80 ns | bit-bang with `static inline` callbacks; 1 us phases (proven ~330 kHz); the IE bit enabled only for reads |
| PY32F071 (UV-K1, K5 V3, K10 Pro; Cortex-M0+, 48 MHz) | CS PF9, SCL PB8, SDA PB9 (K1); SCK PF5, SDIO PF6, CS PF9 (K10 Pro) (radios.md 2.2, 2.3) | STM32-style GPIOx `BSRR`, `MODER`, `OSPEEDR` | bit-bang with BSRR; GPIO speed "high"; SDA direction via `MODER`; hardware SPI only if pins have an SPI AF (check the Puya reference manual / AF table) |
| PY32F030 (UV-K5 "V2") | GPIOB bits 3, 4, 5 (SCN, SCK, SDA) (radios.md) | same family as PY32F071 | BSRR bit-bang; all three pins on one port so one BSRR word can set several lines |
| PY32F040 (RT-860/UV-88) | not extracted | same family | same, pins unknown |
| AT32F421 (RT-890, RT-470X/A36; Cortex-M4, up to 120 MHz) | RT-890 CS PB8, SCL PB9, SDA PB5; RT-470X SCK PA2, SDA PA3, CS PC13 (radios.md 2.4, 2.7) | STM32-like `scr`/`clr` set/clear registers (`GPIOx->scr`, `->clr`), AT32 `GPIOx_ODT` | bit-bang with `scr/clr`; 1-5 us phases proven; RT-470X shares SDA PA3 with BK1080 and needs the FM chip SCL low |
| AT32F403A / AT32A403A (RT-950 Pro, 2 chips; Cortex-M4F, 120 MHz) | shared SCK PE10, SDA PE11; SEN PE8, PE15 (radios.md 2.9) | `scr/clr` registers, all pins on GPIOE | bit-bang with `scr/clr` or 16-bit `GPIOE` stores; reads need >= 2.3 us half period or late sampling (serial-bus.md RT-950 case) |
| AT32F423 (RT-880) | chip 1 SCN PA8 SCK PF6 SDA PC9; chip 2 SCN PC7 SCK PC8 SDA PC6 (radios.md 2.5) | AT32 `scr/clr` | one `bk48xx_hal_t` per chip, with different ports; no pin shared |
| AT32F435 (RT-1000 Pro, inferred) | SCK PC9, SCN PC8, SDA PC7 (radios.md 2.8) | `scr/clr`, M4 at up to 288 MHz | bit-bang with `scr/clr` and a calibrated delay (a 10-iteration loop is not 1 us at this speed; use a cycle counter) |
| GD32F3x0 (A36Plus alt. project, disputed MCU) | SCK PA2, SDA PA3, CS PC13 | STM32-like `BOP`/`BC` registers (`GPIO_BOP`) | `BOP`/`BC` bit-bang or the GD32 SPI with `BDEN/BDOEN` |
| STM32F103 (bare modules) | board dependent | `BSRR`, `CRL/CRH` (direction needs a read-modify-write of CRL/CRH) | BSRR bit-bang; open-drain emulation for SDA is simpler than rewriting `CRL` |
| ESP32 / ESP32-P4 (Pilot Kit V4.9: SCN GPIO29, SCK GPIO30, SDATA GPIO47) | radios.md 2.14 | `GPIO.out_w1ts/w1tc`, `GPIO.enable_w1ts/w1tc` (and `_high` for >= 32) | bit-bang with W1TS/W1TC, or ESP-IDF `spi_master` with `SPI_DEVICE_3WIRE` (see 1.3); delays via `esp_rom_delay_us` |
| AVR/Arduino (bare modules) | board dependent | `PORTx`, `DDRx`, `PINx`; 16 MHz | direct register bit-bang, no delay needed between phases at 16 MHz (62 ns), but add a 1 us wait at the read turnaround (tNXT); flash cost matters (see section 4) |
| RP2040 (Pilot Kit V4.6/V4.7 base) | VHF_SCN/SCK/SDATA nets (radios.md 2.14) | SIO set/clr; PIO | PIO program for 3-wire SPI (speculative) or SIO bit-bang |
| CSK6011B (Retevis C62; Cortex-M3) | SCK PA13, SDA PA7, SCN PA8 (radios.md 2.10) | not researched | bit-bang with the vendor GPIO API; port-level registers if available |
| CMS8S6990 8051 (TD-H3) | SCK P5.4, SCN P5.3, SDA P5.2 (radios.md 2.11) | 8051 bit-addressable ports | not suited to this C99 driver unmodified (indirect calls are expensive; compiler may not support C99 / `uint16_t` efficiently); speculative |
| HR_C7000 (DB25-D PRO) | not extracted | n/a | pin-level callbacks only |

For every family: `delay_us` of 1 us must not be a call that itself costs 3-5 us (a
function pointer + loop). Use the calibrated cycle count `(us * cpu_mhz) / loops_per_cycle`.

## 3. Timing

### 3.1 `delay_us` accuracy

Short delays must never be **shorter** than requested (the chip's 25 ns limits and tNXT >= 1 us are
minimums); being longer only slows the bus. So an overshoot of 20-50 percent on a 1 us wait is
harmless; an undershoot on the read-turnaround wait (bk48xx_bus.c, `bitbang_read`, after
`sda_dir(false)`) breaks the first bit. Implementations:

- Cortex-M0+/M4 at 48-120 MHz: DWT `CYCCNT` (not on M0+) or SysTick `VAL` reload comparison, or a
  hand-counted loop (`subs; bne`, 3 cycles per iteration on M0+, 1 cycle `nop` padded). Calibrate with a
  scope; compiler-dependent loops drift at `-O0` vs `-Os`.
- ESP32: `esp_rom_delay_us`; AVR: `_delay_us` with a compile-time constant; RTOS delays are
  too coarse for microsecond waits.
- Longer `delay_us` (>= 50 us, used by sequences: `bk4829.c` lines 313, 718, 732, 1018 are 50 us, 518
  is 100 us, bk4819.c line 792 is 100 us) should still be busy-wait; they are shorter than any tick.
  Caller-supplied `settle_us` values (`bk4829_wake`, bk4829.c line 184, bk4819.c line 1897) are
  user-configurable.

### 3.2 Long delays, yield to an RTOS

`bk48xx_delay_ms` loops `delay_us(1000)`. Long waits in the drivers (all through `delay_ms`):

| Where | Time | Purpose |
|---|---|---|
| bk4819.c `init` table | `delay_ms` per table entry; one 50 ms (line 211) | reset/settle after init |
| bk4819.c DTMF / tone (lines 1445-1556) | 50 ms lead-in/out plus `ms_each` per tone | tone sequence timing |
| bk4819.c FSK TX (lines 1728-1744) | 20 ms, 20 ms, 5 ms polls, 20 ms | FIFO load and TX done, see docs/bk4819/features/fsk.md "Transmit a packet" |
| bk4819.c (line 1809) | `wait_ms` | user-chosen |
| bk4829.c FSK TX (lines 1237-1241) | 20 ms then up to `timeout_ms` in 5 ms polls | TX done poll |

Those are bus-blocking sequences. On an RTOS, make `delay_us` for >= 1000 us call the RTOS delay
instead: implement `delay_us(user, us)` as `if (us >= 1000) osDelay(us/1000) else spin(us)`, or
override the inline `bk48xx_delay_ms` by providing a HAL variant (future: a `delay_ms` callback
in the HAL, not implemented). Caveats: the 20 ms waits around TX FIFO load are lower bounds
(not upper bounds), so yielding is safe; poll loops (5 ms) tolerate jitter. Do **not** yield in
the middle of a register access: the bus layer needs SCN to stay in one SCN-low window; protect
the HAL with a mutex if two tasks share the bus (also required for the dual-chip case, section 6).

### 3.3 Polling vs the chip's interrupt pin

The chips can route an interrupt to a GPIO pin (docs/common/hardware-integration.md 3.4: REG_34/35
nibble 1 = interrupt; the drivers read `REG_0C` bit 0 and `REG_02`, docs/bk4819/features/fsk.md). Radios.md
shows which radios wire it to an MCU:

| Radio | Interrupt wiring |
|---|---|
| UV-K5 | BK4819 GPIO2 (legacy numbering; pin 30) goes to MCU PB14 with a 10 kohm pull-up (radios.md 2.1, hardware-integration.md 3.4) |
| TD-H3 | P5.1 wired to the BK4819 interrupt line, unused in the stock firmware (radios.md 2.11) |
| others | not documented as wired; RT-880 reads GPIO0 as DCS detect |

If the pin is wired, wire it to an EXTI/GPIO interrupt on the MCU and only read `REG_0C` /
`REG_02` after it fires, rather than polling every 5 ms. The ISR must not touch the bus itself
(too long, ~100 us per access, and it may preempt a main-context access); set a flag and let
the main/RTOS task call `bk4819_*` read functions. (Speculative for K1: the K1 interrupt
wiring is not in the KB.) Check the KB for the polarity and the clear procedure (`REG_02 = 0`)
before enabling an edge interrupt: a level-type request stays asserted until the status is cleared.

### 3.4 FIFO service timing for FSK

From docs/bk4819/features/fsk.md: TX FIFO is 128 words with an almost-empty threshold REG_5E[9:3]
(default 64); RX FIFO is only 8 words with an almost-full threshold REG_5E[2:0] (default 4).
At 1200 baud one word (16 bits) takes ~13.3 ms; at 2400 baud ~6.7 ms. So:

- **RX**: after the almost-full interrupt (4 words) you have the time for 4 more words
  (~53 ms at 1200 baud) before the 8-word RX FIFO overflows. A single register read is ~100 us at
  1 us phases. A 5 ms polling loop is enough at 1200 baud, but a loop that blocks for 20 ms
  delays can overflow. Raise the RX almost-full threshold less and service with the interrupt pin
  where available.
- **TX**: the packet fits the 128-word FIFO, so write all words, then enable TX; no real-time
  service is required (the driver writes one word at a time at ~100 us each: 36 words = 3.6 ms).
- A shorter bus phase (BSRR/SPI, section 1) reduces the burst to about 1 ms for 36 words. Do not
  merge words into one SCN-low interval (see section 1.4).

## 4. Memory

`mise run ref:arm-check` (Cortex-M0+, `-Os`, CMake `MinSizeRel`, `arm-none-eabi-size -t`
over `libbk48xx.a`):

| Object | text (flash, includes const data) | data | bss |
|---|---|---|---|
| `bk48xx_bus.c` | 476 B | 0 | 0 |
| `bk4819.c` | 11 358 B | 0 | 0 |
| `bk4829.c` | 8 293 B | 0 | 0 |
| total | 20 127 B | 0 | 0 |

`.rodata` sections add up to ~2.1 kB of the above (DCS code tables, CTCSS tables, DTMF row/col
words, AGC tables, init tables as `static const`). No RAM is used by the drivers; only the
caller-owned `bk4819_t` / `bk4829_t` context and the stack. The numbers include both chips; a board
with one chip links only one of `bk4819.c` / `bk4829.c`, so ~8-12 kB of flash, 476 B for the bus. Use
`-ffunction-sections -fdata-sections -Wl,--gc-sections` so unused public functions (each
feature function is separate) are dropped by the linker; the library is already
function-granular.

Options to drop features at compile time (future work, not implemented; suggested macros,
speculative): `BK4819_FEATURE_DTMF`, `_FIVE_TONE`, `_FSK`, `_DCS_CTCSS`, `_AGC_TABLES`,
`_SCRAMBLER`, `_SPECTRUM`, `_PROFILES_NICFW/RT470X` (only one init profile), and
`BK48XX_BUS_NO_XFER` or `BK48XX_BUS_NO_BITBANG` to remove one half of `bk48xx_bus.c` when the
HAL is fixed at build time (saves ~200 B). `-flto` and the linker already
remove uncalled functions, so macros are mainly needed when feature functions are
referenced through a profile table. DCS and DTMF tables are the largest const blocks (the DCS
table is 104 x 2 B = 208 B).

On the smallest targets (8-bit AVR with 32 kB flash, 8051 with 64 kB) a 12 kB driver is
heavy; wrapping only the bus layer and a handful of register writes is more realistic than using
the full driver there (speculative).

## 5. Implementation hints per scenario

- **Smallest change, biggest win**: BSRR-style single-store GPIO callbacks (1.2) and a calibrated
  `delay_us` (3.1). This alone keeps the K5/K1 timing at the proven 1 us per phase.
- **Fastest**: SPI 3-wire plus a GPIO-driven SCN (1.3), 1-2 MHz clock.
- **RTOS**: yield only in `delay_ms` (>= 1 ms), never inside a register access; one mutex per bus.

## 6. Dual-chip boards (RT-950 Pro, RT-880, TK11, DB25-D PRO)

- **RT-950 Pro** (docs/radios.md 2.9): two BK4829 share SCK PE10 and SDA PE11 with separate selects
  SEN1 PE8 and SEN2 PE15 (docs/common/serial-bus.md MCU notes). Use **two `bk4829_t` contexts and two
  `bk48xx_hal_t`** (reference/DESIGN.md "Driver context"): the callbacks share the same `scl_set/sda_*`
  functions, only `scn_set` differs, usually through the `user` pointer (a struct holding the select pin).
  Because SCL/SDA are shared, the two contexts are **not** independent: accesses must be serialised
  (one mutex, one critical section or one task owning the bus). Never lower both SCN lines at once.
- SCN must be high on the idle chip while the other is clocked. The bus layer already restores all
  lines high in `end()`.
- RT-880 (two BK4819) uses fully separate buses (separate SCN, SCK and SDATA, radios.md 2.5), so
  the two contexts may run from different tasks without a common lock.
- DB25-D PRO uses two BK4819 (main and local oscillator of a superhet, radios.md 2.12); pins not
  extracted. Treat as two contexts as above.
- Keep reads of the shared SDA at ~2.3 us half period or sample late: with two chips on the line the
  extra loading is a plausible, **unmeasured** contribution to the RT-950 Pro delay (speculative).
- Hardware SPI on the shared lines: one SPI peripheral with two GPIO-driven SCN lines is fine; do
  not use hardware NSS.
