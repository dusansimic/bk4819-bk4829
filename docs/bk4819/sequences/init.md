# BK4819 power-on initialisation

## Summary

After power is applied the BK4819 performs its own soft reset and internal power-up, and the host then writes its own parameters (squelch thresholds, receive volume, AGC, MIC sensitivity, VOX threshold, modulation depth, TX power, sub-audio). Beken specifies no fixed register list. Every working firmware starts with the same two writes (REG_00 = 0x8000, then 0x0000), then REG_37 = 0x1D0F, and ends with REG_3F = 0x0000; the middle differs between lineages. [S0463 p.7] [S0027 p.4] DS

This page lists the init sequence used by each independent lineage, ordered, with the register page for every step. Golden vectors for the main variants are at the end.

## Bus pre-condition

The three SPI lines (SCN, SCK, SDATA) are driven high before the first transfer; DualTachyon sets all three high at the top of its init, agrif's driver sets them high and waits half a clock cycle. [S0001 driver/bk4819.c#L35-L37] [S0040 bk4819/src/lib.rs#L237-L246] MULTI
Register access timing and framing are on the SPI page (another slice). The TRM gives the maximum SCK as 8 MHz. [S0463 p.5-6] DS

## Canonical stock-style init (DualTachyon S0001 `BK4819_Init`)

Ordered writes; no delays. REG_xx link = register page. [S0001 driver/bk4819.c#L33-L68] [S0001 driver/bk4819.c#L171-L180] SINGLE

| # | Write | Meaning |
|---|---|---|
| 1 | REG_00 = 0x8000 | soft reset asserted ([REG_00](../registers/REG_00.md)) |
| 2 | REG_00 = 0x0000 | reset released |
| 3 | REG_37 = 0x1D0F | power up: band gap, XTAL, DSP on; RF LDO 2.4 V ([REG_37](../registers/REG_37.md)) |
| 4 | REG_36 = 0x0022 | PA bias 0, PACTL off, PA gain1 = 4, gain2 = 2 ([REG_36](../registers/REG_36.md)) |
| 5-11 | REG_13 = 0x03BE, REG_12 = 0x037B, REG_11 = 0x027B, REG_10 = 0x007A, REG_14 = 0x0019, REG_49 = 0x2A38, REG_7B = 0x8420 | RX AGC table "mode 0" ([REG_10](../registers/REG_10.md)..[REG_14](../registers/REG_14.md); REG_49/REG_7B on K2b pages) |
| 12 | REG_19 = 0x1041 | MIC AGC enabled (bit 15 = 0) ([REG_19](../registers/REG_19.md)) |
| 13 | REG_7D = 0xE940 | MIC sensitivity 0 (K2b page) |
| 14 | REG_48 = 0xB3A8 | AF RX gain: gain1 0 dB, gain2 = 58 (0x3A), DAC gain 8 (K2b page) |
| 15-30 | REG_09 = 0x006F, 0x106B, 0x2067, 0x3062, 0x4050, 0x5047, 0x603A, 0x702C, 0x8041, 0x9037, 0xA025, 0xB017, 0xC0E4, 0xD0CB, 0xE0B5, 0xF09F | DTMF/SelCall coefficient table ([REG_09](../registers/REG_09.md)) |
| 31 | REG_1F = 0x5454 | RF PLL/VCO trim ([REG_1F](../registers/REG_1F.md)) |
| 32 | REG_3E = 0xA037 | VCO band threshold ([REG_3E](../registers/REG_3E.md)) |
| 33 | REG_33 = 0x9000 | GPIO output state: GPIO2 off, others enabled low ([REG_33](../registers/REG_33.md)); the driver also records 0x9000 as its shadow state |
| 34 | REG_3F = 0x0000 | all interrupts off ([REG_3F](../registers/REG_3F.md)) |

Total 34 register writes. [S0001 driver/bk4819.c#L39-L67] SINGLE

After this the DualTachyon firmware (RADIO_SetupRegisters) does the following before it considers the chip configured: drains pending interrupts (loop: while REG_0C bit 0 is set, write REG_02 = 0 and wait 1 ms), writes REG_3F = 0, REG_7D with the EEPROM mic gain, sets the frequency, squelch, filter GPIOs, REG_48 = 0xB3A8, then writes the interrupt mask. [S0001 radio.c#L495-L612] SINGLE

Corroboration: the Ghidra decompile of the original Quansheng firmware in the opensheng repository has the same order (reset, REG_37, REG_36 = 0x22, AGC table, REG_19, REG_7D, REG_48, sixteen REG_09 writes, REG_1F, REG_3E) with unresolved literals, except that it writes REG_33 = 0x8000 and REG_35 = 0x0001 before REG_3F = 0. Resolved arithmetic: REG_09's second write = REG_19's literal + 0x2A = 0x106B, so REG_19 = 0x1041; REG_3E = (REG_09 eleventh literal 0xA025) + 0x12 = 0xA037. [S0086 src/bk4819_ll.c#L79-L119] INFER (arithmetic)

## Variants by lineage

### DualTachyon lineage (OneOfEleven, egzumer, F4HWN, fagci, losehu, joaquimorg, ...)

All keep the structure of the canonical init and differ only in a few values. [S0001 driver/bk4819.c#L33-L68] SINGLE

| Fork | Difference from canonical | Sources |
|---|---|---|
| OneOfEleven | REG_36 = 0x0022 after REG_37; AGC enabled via a helper (`EnableAGC` unless the AM fix is built in); MIC gain 31 set by its own function (writes REG_7D); REG_48 written as (11<<12)\|(58<<4)\|8 (= 0xB3A8); extra "sub-audible" config; GPIO state initialised first; REG_3E written as decimal 41015 (= 0xA037) | [S0002 driver/bk4819.c#L52-L115] SINGLE |
| egzumer, F4HWN, joaquimorg, nsnw minimal | REG_13/12/11/10/14/49/7B written by `InitAGC(false)` then `SetAGC(true)` (read-modify-write of REG_7E: bit 15 = 0 auto, index 3); REG_19 = 0b0001000001000001 (= 0x1041); REG_7D = 0xE940; REG_48 same; DTMF table as a loop of 16 values | [S0003 driver/bk4819.c#L51-L125, L243-L326], [S0004 driver/bk4819.c#L51-L125], [S0257 src/driver/bk4819.c#L80-L154], [S0155 driver/bk4819.c#L38-L92] SINGLE |
| fagci mod, PUNKTRACKER, angelllive port, uvk5-fagci-reborn, MCFW | `SetAGC(0)` instead of InitAGC; REG_7D = 0xE94F; REG_48 = 0xB3A8 literal | [S0081 driver/bk4819.c#L37-L60], [S0042 driver/bk4819.c#L39-L62], [S0044 driver/bk4819.c#L35-L67], [S0238 src/driver/bk4819.c#L79-L102], [S0191 driver/bk4819.c#L48-L83] SINGLE |
| fagci s0v4 | like fagci reborn plus after REG_3F: PA GPIO off, PA off, interrupt-drain loop (1 ms steps), REG_7D = 0xE94F \| 10, REG_74 = 0xAF1F (3 kHz TX response), GPIO0 high (RX enable), REG_48 recomputed, DTMF off, REG_40 deviation from settings | [S0248 src/driver/bk4819.c#L47-L96] SINGLE |
| fagci hawk5 | split into helpers, called in this order: reset pair, REG_37 = 0x1D0F, REG_33 = 0x9000, PA off (REG_36), REG_1E = 0x4C58, REG_1F = 0x5454, AGC, REG_3F = 0, REG_3E = 0xA037; DTMF coefficient table; REG_48 audio; wait loop on REG_0C bit 0 (REG_02 = 0, 1 ms); REG_19 = 0x1041, REG_7D = 0xE940 \| mic, REG_74 = 0xAF1F; GPIO0 high (RX enable); DTMF off; REG_40 deviation | [S0075 src/driver/bk4819.c#L1205-L1277] SINGLE |
| losehu | identical values written through register groups (`initRegisters`, `audioRegisters`, `finalRegisters`) | [S0128 driver/bk4819.c#L57-L131] SINGLE |
| mobilinkd, M0LTE | adds DTMF off, REG_31 mask clear (scrambler, VOX, compander), then REG_30 = 0x0004 for 250 ms to let the mic-line DC bias settle (RX DSP off), reads REG_40 top bits | [S0131 driver/bk4819.c#L39-L110] SINGLE |
| igimalek SU75 | no AGC table call (only REG_13 = 0x03BE), then 50 ms delay, RX turn-on, 10 ms delay | [S0100 driver/bk4819.c#L71-L125] SINGLE |

### Rust ports

| Source | Sequence | Sources |
|---|---|---|
| agrif uvk5-rust | bus lines high, half-clock wait, REG_00 reset pair, REG_37 = band-gap/XTAL/DSP/reserved-bit-3 on with RF LDO 2.4 V (= 0x1D0F), REG_36 gain2 = 0b010, gain1 = 0b100 (= 0x0022); then GPIO6/5 outputs enabled; nothing else | [S0040 bk4819/src/lib.rs#L237-L250], [S0040 k5firmware/src/main.rs#L177-L190] SINGLE |
| Kezii rQuansheng | port of the egzumer init: reset, REG_37 (0x1D0F), REG_36, InitAGC + REG_7E fix, REG_19 = 0x1041, REG_7D mic gain, REG_48 (58, 8), 16 DTMF coefficients, REG_1F = 0x5454, REG_3E = 0xA037, REG_33 = 0x9000, interrupts off | [S0116 cross/rquansheng/src/bk4819/driver.rs#L113-L186] SINGLE |

### Beken reference driver (opensheng `RF_Initial`, also an STM32 demo)

Ordered, with the vendor macros' default constants. The sequence is deliberately smaller: no REG_36, REG_19 or REG_33 writes. [S0086 src/bk_driver.c#L26-L65] [S0086 inc/bk_include.h#L58-L94] SINGLE

1. REG_00 = 0x8000, REG_00 = 0x0000.
2. REG_37 = 0x1D00 \| 0xF = 0x1D0F ("power up RF").
3. Squelch: REG_4D = 0xA000 \| glitch-in (0x04) = 0xA004; REG_4E = 0x6F00 \| glitch-out (0x16) = 0x6F16; REG_4F = (noise-out 0x2F << 8) \| noise-in 0x2E = 0x2F2E; REG_78 = (rssi-in 0x47 << 8) \| rssi-out 0x46 = 0x4746.
4. AGC mode 0: REG_13 = 0x03BE, REG_12 = 0x037B, REG_11 = 0x027B, REG_10 = 0x007A, REG_14 = 0x0019, REG_49 = 0x2A38, REG_7B = 0x8420.
5. REG_7D = MIC_GAIN (16) \| 0xE940 = 0xE950.
6. REG_48 = 0xB000 \| (59 << 4) \| 15 = 0xB3BF.
7. REG_1F = 0x5454 (comment: lower VCO current), REG_3E = 0xAAAA (comment: 415..650 MHz).

Optional steps shown commented-out: crystal selection (REG_3B/3C/3D/40/41, see [REG_3C](../registers/REG_3C.md)), TX deviation REG_40, PA REG_36, CTCSS thresholds REG_52. The sample driver written for the Quansheng radio (bk4819_init) calls this routine, waits ~1 s after enabling the chip's supply pin, then sets REG_3F = 0x0200 (CTCSS/CDCSS tail) and clears REG_02. [S0086 src/bk4819.c#L208-L231] SINGLE

The vendor STM32 demo performs only: reset pair and REG_37 = 0x1D00 \| 0x0F; the rest of its set-up is under `#if 0` and shows, as comments, REG_1F = 0x5454 ("2020.9.5 rfpll_regvco_vbit = 0101", previously 0x1454 and 0x1858), REG_25 = 0xC1BA, REG_77 = 0x88EF, REG_3E = 0xA037 ("must be changed for V3 chips") and REG_13 = 0x037E. [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L281-L314] SINGLE

### RT-890 family (RT-890 open firmware, OEFW community, omegatee APRS fork)

Ordered: reset pair, REG_37 = 0x1D0F, AGC mode 0 (13, 12, 11, 10, 14, 49, 7B), REG_33 = 0x1F00 (0x5700 on PCB 2.1 in the community firmware), REG_35 = 0, REG_1E = 0x4C58, REG_1F = 0xA656, REG_3E = calibration threshold, REG_3F = 0, REG_2A = 0x4F18, REG_53 = 0xE678, REG_2C = 0x5705, REG_4B = 0x7102, REG_77 = 0x88EF, REG_26 = 0x13A0, four AF-response coefficient pairs from calibration (REG_75, 54/55, 74, 44/45), then RX enable (REG_37 = 0x1F0F, 10 ms delay, REG_30 = 0x0200, REG_30 = 0xBFF1) and REG_47 = 0x6040 (mute). No MIC/volume registers are written during init. [S0225 driver/bk4819.c#L211-L235, L281-L287] SINGLE
The community fork keeps the order and omits REG_77; the omegatee fork writes REG_36 = 0x0022 and REG_77 = 0x88EF, finishes with its own AGC (REG_7B = 0xAE34, REG_7C = 0x8000), REG_3D = 0x2AAB and REG_3E = 0x8E6A. [S0269 driver/bk4819.c#L190-L219] [S0268 driver/bk4819.c#L196-L235]

### nicFW (RT-890, independent driver)

Data-driven: a byte table of (register, hi, lo) triples with `0xFE n` = wait n x 10 ms and `0xFF` = end. Delay placement: after the reset pair, 50 ms. Writes: REG_37 = 0x1D0F, REG_49 = 0x2A38, REG_7B = 0x8420, REG_7D = 0xE94C, REG_7E = 0x302E, REG_2E = 0x0204, REG_40 = 0x34F1, REG_2A = 0x4F18, REG_28 = 0x5638, REG_29 = 0xAB24, REG_31 = 0, REG_47 = 0x6040, REG_1F = 0xA656, REG_1E = 0x4C58, REG_3E = 0xA037, REG_34 = 0, REG_35 = 0, REG_4D = 0xA029, REG_4E = 0x6F22, REG_53 = 0xE66E, REG_77 = 0x88EF and the 16 REG_09 coefficients. The AGC table (REG_10..14) is written later when a VFO is applied (REG_14 = 0x0019, REG_13..REG_10 from a gain index table). A "receive" table then sets REG_37 = 0x1D0F, REG_02 = 0, REG_29 = 0x2B24, REG_75 = 0xE102, REG_54 = 0x9009, REG_55 = 0x31A9, REG_48 = 0xB2A8, REG_21 = 0x06D8, REG_24 = 0x8C7E, REG_3F = 0x0800. [S0235 nicfw/bk4819/bk4819.h#L10-L75] [S0235 nicfw/bk4819/bk4819.c#L92-L113] SINGLE

### Stock-firmware reverse engineering (RT-470X, Talkpod A36, TD-H3, A36Plus, RT-1000, C62)

These radios share a common stock init table (an RT-890-like family) that differs from the UV-K5 one: more registers, different REG_1F (0xA656), no REG_36/REG_19/REG_33 writes, interrupt mask 0x07FE, squelch and AGC extras, and a TX compressor at the end.

RT-470X (stock disassembly, "CONFIRMED" order): reset pair, 0x37 = 0x1D0F, AGC (13, 12, 11, 10, 14), 0x49 = 0x2A38, 0x7B = 0x8420, 0x7D = 0xE952, 0x48 = 0xB3FF, 0x1E = 0x4C58, 0x1F = 0xA656, 0x3E = 0xA037, 0x3F = 0x07FE, 0x2A = 0x7FFF, 0x28 = 0x6B00, 0x53 = 0xE678, 0x2C = 0x5705, 0x4B = 0x7102, 0x40 = (read & 0xF000) \| 0x04D2, 0x77 = 0x88EF, 0x26 = 0x13A0, 0x4E = 0x6F15, 0x4F = 0x3F3E, 16 x REG_09, 0x74 = 0xFA02, 0x44 = 0x8F88, 0x45 = 0x3201, REG_31 &= ~0x0008, 0x28 = 0x6B38, 0x29 = 0xB4CB. The init table is sent twice at boot (soft reset each time): once at start and again after the boot screen. REG_19, REG_36, REG_33, REG_46/79/7A, REG_35 are never written by init. [S0070 docs/bk4819.md#L40-L93] SINGLE

Talkpod A36 (reimplementation checked against its stock firmware notes): the same table, 2 ms between reset assert and release, REG_3F mask passed as `IRQ_ENABLE`; stock A36 notes list the same order. [S0195 drivers/bk4819.c#L72-L106] [S0195 docs/stock-firmware.md#L66-L69] SINGLE
A36Plus: same values, slightly different order (REG_53 and one REG_09 entry early, REG_28 = 0x6B38 between REG_09 entries, 0x29/0x40/0x31 at the end), then a frequency write. The delay between reset assert and release is a software loop `bk4819_delay(1000)` of unspecified unit. [S0108 Drivers/BK4819/bk4819.c#L123-L178] SINGLE
TD-H3 (stock table "in order"): after the reset pair, 50 ms; then REG_37, AGC, 0x49, 0x7B, 0x7D = 0xE94C, 0x7E = 0x302E, 0x2E, 0x40 = 0x34F1, 0x2A = 0x4F18, 0x28 = 0x5638, 0x29 = 0xAB24, 0x31 = 0, 0x47 = 0x6040, 0x1F = 0xA656, 0x1E, 0x3E = 0xA037, 0x34 = 0, 0x35 = 0, 0x33 = 0xBD00, 0x4D = 0xA029, 0x4E = 0x6F22, 0x53 = 0xE66E, 0x77 = 0x88EF; REG_09 x 16 afterwards. This is the same table nicFW sends (nicFW has the AGC writes and REG_33 commented out). [S0125 fw/bk4819.c#L67-L95] SINGLE
RT-1000: reset, 10 ms, release, 0x37, AGC default, REG_33/34/35 = 0, 0x1E = 0x4C58, 0x1F = 0xA656, 0x3E = 0xA037, 0x7D = 0xE950, 0x26 = 0x13A0, filter table, RX on, 0x71 = 0, scrambler off, AF mute. [S0065 firmware/src/bk4819.c#L81-L107] SINGLE
C62 (reconstruction from the stock image): reset pair, 0x37 = 0x1D0F, AGC table 0, 0x7D = 0xE950, 0x48 = 0xB3B4, modulation profile 0 (nothing), 0x1E, 0x1F = 0xA656, 0x25 = 0xC1BA, 0x77, 0x4E = 0x6F15, 0x4F = 0x3F3E, 0x26, 0x1A = 0x5C00, 0x2A = 0x7FFF, 0x3E = 0xA037, 0x3F = 0x07FE, 0x2A = 0x4F18, 0x28 = 0x6B00, 0x53, 0x2C, 0x4B. [S0211 reconstructed/radio/bk4819.c#L165-L191] SINGLE
C62 custom firmware (OE3ANC): table with REG_33 = 0x0060 first, then the common table including 0x7D = 0xE959, 0x48 = 0xB3C1, 0x3F = 0x07FE; REG_40 low 12 bits to 0x04D2, REG_31 bit 3 (compander) cleared, REG_28 = 0x6B38, REG_29 = 0xB4CB, REG_36 = 0xDFBF, REG_47 = 0x6040, a 250 ms ADC-on bias settle, restore. [S0157 drivers/bk4819/radio.c#L24-L35, L142-L204] SINGLE

### Other minimal inits

| Source | Sequence | Sources |
|---|---|---|
| ESP32-P4 airband receiver | reset pair, 0x37 = 0x1D0F, 0x36 = 0x0022, AGC 0x03BE/0x037B/0x027B/0x007A/0x0000 with 0x49 = 0x1920 (AM), 0x7B = 0x8420, 0x19 = 0x1041, 0x7D = 0xE940, 0x48 = 0xB3A8, 0x1F = 0x5454, 0x3E = 0xA037, 0x33 = 0x9000, 0x3F = 0, 0x43 = 0x49A8, 0x47 = 0x6740 (AM), 0x37 = 0x1F0F, 0x30 = 0, 0x30 = RX word | [S0144 firmware/main/airband_bk4819.c#L53-L77] SINGLE |
| TinyRT Arduino | reset, REG_30 = 0, REG_33 = 0xEFEF, REG_35 = 1, REG_34 = 0, AF mute, AGC, squelch, interrupt clear, XTAL, REG_36 = 0, REG_3E = 0xA037, REG_48, REG_49 = 0x2A38, REG_1F = 0x5454, AFC | [S0009 src/BK4819.cpp#L327-L412] SINGLE |

## Delays and timing observed

| Delay | Where | Sources |
|---|---|---|
| none between the reset writes | DualTachyon lineage, Beken reference, RT-890, agrif | [S0001 driver/bk4819.c#L39-L40], [S0225 driver/bk4819.c#L213-L214] |
| 2 ms between assert and release | Talkpod | [S0195 drivers/bk4819.c#L98-L100] SINGLE |
| 10 ms | RT-1000 | [S0065 firmware/src/bk4819.c#L89-L91] SINGLE |
| 50 ms after release | nicFW (0xFE 0x05 = 5 x 10 ms), TD-H3 stock | [S0235 nicfw/bk4819/bk4819.c#L103-L104], [S0125 fw/bk4819.c#L87-L89] |
| ~1 s after enabling chip supply | gabizro bk4819_init | [S0086 src/bk4819.c#L212-L214] SINGLE |
| 50 ms after init + RX on + 10 ms | igimalek SU75 (comment: fixes receive after power-up) | [S0100 driver/bk4819.c#L122-L124] SINGLE |
| 250 ms | REG_30 = 0x0004 mic-bias settle for digital modes (1 uF; scales with capacitor, 2.5 s for 10 uF) | [S0131 driver/bk4819.c#L99-L104], [S0157 drivers/bk4819/radio.c#L188-L199] |
| 10 ms between REG_37 = 0x1F0F/0x1D0F and REG_30 | RT-890 RX/TX start | [S0225 driver/bk4819.c#L283-L287, L592-L594] SINGLE |
| 1 ms per poll | wait until REG_0C bit 0 clears after init (crystal/interrupt settle) | [S0075 src/driver/bk4819.c#L1237-L1242], [S0248 src/driver/bk4819.c#L74-L77] SINGLE |

Wake from sleep is REG_37 = 0x1D0F (then RX start writes 0x1F0F); idle ~3 mA, sleep ~200-300 uA per the TRM. [S0463 p.23] [S0070 docs/bk4819.md#L142]

## BK4829

The BK4829 uses a longer init list (REG_37 = 0x9D1F, REG_10..14 = 0x0318/0x033A/0x03DB/0x03DF/0x0210, REG_3E = 0x94C6, and others). It is documented on the BK4829 pages (K5a), not here. [S0005 App/driver/bk4829.c#L109-L190] SINGLE

## Vendor default (reset) values for registers 0x00-0x3F

Whole-register defaults from the V1.1 "Default Value" table (hex). "-" means no value is given (read-only/status or unspecified). [S0466 p.25-26] DS

| Reg | Default | Reg | Default | Reg | Default | Reg | Default |
|---|---|---|---|---|---|---|---|
| 00 | 4819 | 10 | 0038 | 20 | 0000 | 30 | 0000 |
| 01 | - | 11 | 025A | 21 | 06D8 | 31 | 0000 |
| 02 | - | 12 | 037B | 22 | 4D08 | 32 | 0244 |
| 03 | - | 13 | 03DE | 23 | 8410 | 33 | FF00 |
| 04 | - | 14 | 0000 | 24 | 8C5E | 34 | 0000 |
| 05 | 7812 | 15 | 8005 | 25 | C1BA | 35 | 0000 |
| 06 | - | 16 | 0000 | 26 | 33B0 | 36 | 003F |
| 07 | - | 17 | 0000 | 27 | 1430 | 37 | 1F00 |
| 08 | - | 18 | 4525 | 28 | 6B38 | 38 | 3A98 |
| 09 | - | 19 | 9041 | 29 | AB40 | 39 | 0271 |
| 0A | - | 1A | 5850 | 2A | 4711 | 3A | 049A |
| 0B | - | 1B | 2200 | 2B | C000 | 3B | 5880 |
| 0C | - | 1C | 0000 | 2C | 5B05 | 3C | 4F88 |
| 0D | - | 1D | 0000 | 2D | 1038 | 3D | 2AAB |
| 0E | - | 1E | 4C58 | 2E | 0204 | 3E | 8E6A |
| 0F | - | 1F | A656 | 2F | F49B | 3F | 0000 |

Differences in the 2021 V3 list: REG_1E = 4C51, REG_1F = 5454; all other 0x00-0x3F defaults are identical. V1.1's revision history records that REG_1E and REG_1F were corrected (1.0 -> 1.1). [S0471 p.16] [S0466 p.27] DS

Registers with a default value only (no field description and no firmware use found in this slice): REG_05 (0x7812), REG_15 (0x8005), REG_16/17 (0x0000), REG_1B (0x2200), REG_1C/1D (0x0000), REG_22 (0x4D08), REG_23 (0x8410), REG_2D (0x1038), REG_3A (0x049A). Leave them untouched. REG_03 is mentioned only in a vendor note: for the "beep out for TX" AF route, set REG_03[9] = 1 to enable AF (2020 V3 list, REG_47 row); nothing in the code reads or writes REG_03. [S0454 p.8] [S0466 p.25] DS

## Open questions

- REG_33 / REG_35 initial value: the DualTachyon port (0x9000, REG_35 untouched) and the stock decompile (0x8000, REG_35 = 1) disagree; the difference is only the unused GPIO2 pin. See [conflicts](../../conflicts.md#c012).
- Whether the REG_19 = 0x1041 (MIC AGC on) of the K5 family is deliberate stock behaviour: all other stock tables leave the chip default (AGC off).
- REG_1F: 0x5454 vs 0xA656 (K5 family vs the rest); both work on their boards, there is no source explaining the board dependency.
- Delay between reset assert and release is not specified by Beken; observed values range from none to 50 ms.

## Golden vectors

Writes are `[register, value]` in the exact order. `delays_ms` (extension field) lists `[writes_already_done, milliseconds]` pauses. `reads` are mock values returned by the chip for read-modify-write steps (the vendor default values are used: REG_40 = 0x34D0, REG_31 = 0x0000). Values were taken from the cited sources' literals; REG_4D/4E/4F/78/7D/48 values of the Beken reference vector were computed from the macro constants named in its header.

```yaml golden
- name: init_dualtachyon_stock
  op: init
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x36, 0x0022]
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x19, 0x1041]
    - [0x7D, 0xE940]
    - [0x48, 0xB3A8]
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x603A]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
    - [0x1F, 0x5454]
    - [0x3E, 0xA037]
    - [0x33, 0x9000]
    - [0x3F, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L33-L68", "S0001 driver/bk4819.c#L171-L180", "S0086 src/bk4819_ll.c#L79-L119"]

- name: init_beken_reference_rf_initial
  op: init
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x4D, 0xA004]
    - [0x4E, 0x6F16]
    - [0x4F, 0x2F2E]
    - [0x78, 0x4746]
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x7D, 0xE950]
    - [0x48, 0xB3BF]
    - [0x1F, 0x5454]
    - [0x3E, 0xAAAA]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0086 src/bk_driver.c#L26-L65", "S0086 src/bk_driver.c#L67-L80", "S0086 inc/bk_include.h#L58-L94"]

- name: init_nicfw_rt890
  op: init
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x7D, 0xE94C]
    - [0x7E, 0x302E]
    - [0x2E, 0x0204]
    - [0x40, 0x34F1]
    - [0x2A, 0x4F18]
    - [0x28, 0x5638]
    - [0x29, 0xAB24]
    - [0x31, 0x0000]
    - [0x47, 0x6040]
    - [0x1F, 0xA656]
    - [0x1E, 0x4C58]
    - [0x3E, 0xA037]
    - [0x34, 0x0000]
    - [0x35, 0x0000]
    - [0x4D, 0xA029]
    - [0x4E, 0x6F22]
    - [0x53, 0xE66E]
    - [0x77, 0x88EF]
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x603A]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
  reads: []
  result: null
  delays_ms: [[2, 50]]
  order_matters: true
  confidence: SINGLE
  sources: ["S0235 nicfw/bk4819/bk4819.h#L10-L60", "S0235 nicfw/bk4819/bk4819.c#L92-L113"]

- name: init_rt890_oefw_before_af_response
  op: init_prefix
  args: {band_selection_threshold: 0x8E6A}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x33, 0x1F00]
    - [0x35, 0x0000]
    - [0x1E, 0x4C58]
    - [0x1F, 0xA656]
    - [0x3E, 0x8E6A]
    - [0x3F, 0x0000]
    - [0x2A, 0x4F18]
    - [0x53, 0xE678]
    - [0x2C, 0x5705]
    - [0x4B, 0x7102]
    - [0x77, 0x88EF]
    - [0x26, 0x13A0]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0225 driver/bk4819.c#L144-L153", "S0225 driver/bk4819.c#L211-L228", "S0268 driver/bk4819.c#L207"]

- name: init_stock_rt470x
  op: init
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x7D, 0xE952]
    - [0x48, 0xB3FF]
    - [0x1E, 0x4C58]
    - [0x1F, 0xA656]
    - [0x3E, 0xA037]
    - [0x3F, 0x07FE]
    - [0x2A, 0x7FFF]
    - [0x28, 0x6B00]
    - [0x53, 0xE678]
    - [0x2C, 0x5705]
    - [0x4B, 0x7102]
    - [0x40, 0x34D2]
    - [0x77, 0x88EF]
    - [0x26, 0x13A0]
    - [0x4E, 0x6F15]
    - [0x4F, 0x3F3E]
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x603A]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
    - [0x74, 0xFA02]
    - [0x44, 0x8F88]
    - [0x45, 0x3201]
    - [0x31, 0x0000]
    - [0x28, 0x6B38]
    - [0x29, 0xB4CB]
  reads: [[0x40, 0x34D0], [0x31, 0x0000]]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0070 docs/bk4819.md#L53-L93", "S0070 docs/bk4819-regwrites.md", "S0195 docs/stock-firmware.md#L66-L69"]

- name: init_talkpod_a36_stock_style
  op: init
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x7D, 0xE952]
    - [0x48, 0xB3FF]
    - [0x1E, 0x4C58]
    - [0x1F, 0xA656]
    - [0x3E, 0xA037]
    - [0x3F, 0x07FE]
    - [0x2A, 0x7FFF]
    - [0x28, 0x6B00]
    - [0x53, 0xE678]
    - [0x2C, 0x5705]
    - [0x4B, 0x7102]
    - [0x40, 0x34D2]
    - [0x77, 0x88EF]
    - [0x26, 0x13A0]
    - [0x4E, 0x6F15]
    - [0x4F, 0x3F3E]
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x603A]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
    - [0x74, 0xFA02]
    - [0x44, 0x8F88]
    - [0x45, 0x3201]
  reads: [[0x40, 0x34D0]]
  result: null
  delays_ms: [[1, 2]]
  order_matters: true
  confidence: SINGLE
  sources: ["S0195 drivers/bk4819.c#L72-L106", "S0195 docs/stock-firmware.md#L66-L69"]

- name: init_a36plus
  op: init
  args: {}
  writes:
    - [0x00, 0x8000]
    - [0x00, 0x0000]
    - [0x37, 0x1D0F]
    - [0x13, 0x03BE]
    - [0x12, 0x037B]
    - [0x53, 0xE678]
    - [0x09, 0x603A]
    - [0x11, 0x027B]
    - [0x10, 0x007A]
    - [0x14, 0x0019]
    - [0x49, 0x2A38]
    - [0x7B, 0x8420]
    - [0x48, 0xB3FF]
    - [0x1E, 0x4C58]
    - [0x1F, 0xA656]
    - [0x3E, 0xA037]
    - [0x3F, 0x07FE]
    - [0x2A, 0x7FFF]
    - [0x28, 0x6B00]
    - [0x7D, 0xE952]
    - [0x2C, 0x5705]
    - [0x4B, 0x7102]
    - [0x77, 0x88EF]
    - [0x26, 0x13A0]
    - [0x4E, 0x6F15]
    - [0x4F, 0x3F3E]
    - [0x09, 0x006F]
    - [0x09, 0x106B]
    - [0x09, 0x2067]
    - [0x09, 0x3062]
    - [0x09, 0x4050]
    - [0x09, 0x5047]
    - [0x09, 0x702C]
    - [0x09, 0x8041]
    - [0x09, 0x9037]
    - [0x28, 0x6B38]
    - [0x09, 0xA025]
    - [0x09, 0xB017]
    - [0x09, 0xC0E4]
    - [0x09, 0xD0CB]
    - [0x09, 0xE0B5]
    - [0x09, 0xF09F]
    - [0x74, 0xFA02]
    - [0x44, 0x8F88]
    - [0x45, 0x3201]
    - [0x29, 0xB4CB]
    - [0x40, 0x34D2]
    - [0x31, 0x0000]
  reads: [[0x40, 0x34D0], [0x31, 0x0000]]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0108 Drivers/BK4819/bk4819.c#L123-L178"]
```

See also (source conflicts): [C019](../../conflicts.md#c019) REG_19 MIC AGC at init; [C052](../../conflicts.md#c052) REG_1E / REG_1F defaults and the REG_1F VCO comment; [C061](../../conflicts.md#c061) Lineage independence corrections (affects MULTI tags).
