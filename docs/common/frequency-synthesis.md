# Frequency synthesis and tuning

Covers the RF frequency word (REG_38 / REG_39), band ranges per chip, the reference crystal and its trim, the
band-select threshold, the intermediate-frequency selector, how implementations retune, and settle times.
Both chips use the same word format; they differ in guaranteed band coverage and in a few default values.
Chip-specific vectors: [BK4819 set-frequency](../bk4819/sequences/set-frequency.md),
[BK4829 set-frequency](../bk4829/sequences/set-frequency.md).

## Summary

- RF frequency is programmed as one 32-bit integer in **10 Hz units**, split over REG_38 (low 16 bits) and REG_39
  (high 16 bits). Reset value 0x0271_3A98 = 40 975 000 = **409.75 MHz**. [S0463 p.28] [S0027 p.22] [S0466 p.14] [S0486 p.21] (DS)
- The word is the **wanted RF frequency** for both RX and TX; the chip subtracts the IF internally in RX
  (synthesizer locks at Ndiv x (f_wanted - f_IF) in RX, Ndiv x f_wanted in TX). [S0455 p.4] [S0275 p.8] (DS)
- Settling after a frequency change is "< 0.3 ms" per the datasheets; to start the VCO calibration/lock, firmware
  re-triggers it by writing REG_30 to a different value and back (0 then the RX value, or 0x0200 then the RX value). (MULTI, below)
- Default crystal 26 MHz; REG_3B is a trim in 5 Hz steps of the reference word. [S0466 p.14] (DS)
- Coverage differs by chip and by document: see [Band ranges](#band-ranges-and-conflicts).

## Frequency word (REG_38 / REG_39)

| Register | Bits | Meaning | Reset | Conf. | Sources |
|---|---|---|---|---|---|
| REG_38 | 15:0 | low 16 bits of frequency, 10 Hz units | 0x3A98 | DS | [S0466 p.14] [S0486 p.21] [S0463 p.28] |
| REG_39 | 15:0 | high 16 bits of frequency, 10 Hz units | 0x0271 | DS | [S0466 p.14] [S0486 p.21] [S0463 p.28] |

Formulas (identical on both chips):

```
word      = f_Hz / 10                       (frequency must be a multiple of 10 Hz)
REG_38    = word & 0xFFFF
REG_39    = (word >> 16) & 0xFFFF
f_Hz      = ((REG_39 << 16) | REG_38) * 10
```

[S0463 p.28] (DS). The datasheet example: 409.75 MHz -> word 40 975 000 -> REG_39 = 0x0271, REG_38 = 0x3A98. [S0027 p.22] (DS)

Largest word needed: 1300 MHz = 130 000 000 = 0x07BFA480, so REG_39 never exceeds 0x07BF in practice (derived). The
frequency-counter read-out uses the same 10 Hz unit with an 11-bit high part (REG_0D[10:0]). [S0463 p.37] (DS)

Implementation details (all agree on the word, they differ on rounding and write order):

| Detail | What implementations do | Conf. | Sources |
|---|---|---|---|
| Unit of internal frequency variable | K5-family firmware stores frequencies already in 10 Hz units and writes them unchanged | MULTI | [S0001 driver/bk4819.c#L321-L325] [S0070 docs/bk4819.md#L145-L152] [S0046 openocd/fw_annotated.c#L19594-L19603] |
| Hz in, divide by 10 | most Rust/C++ drivers take Hz and truncate: `hz / 10` | MULTI | [S0084 drivers/bk4829/src/lib.rs#L343-L347] [S0116 cross/rquansheng/src/bk4819/driver.rs#L334-L342] [S0147 Source/radio.c#L268-L272] |
| Rounding | K10 Pro rounds to nearest: `(hz + 5) / 10` | SINGLE | [S0095 v7/board/bk4829.c#L254-L256] |
| Write order | REG_38 (low) first, then REG_39 (high) | MULTI | [S0001 driver/bk4819.c#L321-L325] [S0086 src/bk_driver.c#L130-L135] [S0046 openocd/fw_annotated.c#L19601-L19602] [S0225 driver/bk4819.c#L294-L300] [S0084 drivers/bk4829/src/lib.rs#L343-L347] |
| Reverse order | REG_39 first, then REG_38 (RT-890 nicFW, RT-950 nicAI950); works on hardware, so order is not critical when a REG_30 retrigger follows | SINGLE each | [S0235 nicfw/bk4819/bk4819.c#L131-L138] [S0147 Source/radio.c#L268-L272] |
| Read-back | REG_38/REG_39 read back as written; K10 Pro verifies after a full tune | SINGLE | [S0095 v7/board/bk4829.c#L251-L282] |

Order caveat: the "pair" is not latched atomically by any documented mechanism; between the two writes the chip may
momentarily hold a mixed word. Drivers hide that by keeping the receiver off (REG_30 = 0) or by retriggering
afterwards (see [Tuning sequences](#tuning-sequences)). (INFER: no datasheet statement; nicFW writes REG_30 = 0 before the pair.)

## Band ranges and conflicts

Every document that states chip coverage, with the numbers exactly as written (MHz):

| Source | Chip | Low band | High band | Notes | Conf. |
|---|---|---|---|---|---|
| BK4819 Datasheet Rev.1.0 (2018) [S0455 p.1, p.7-8] | BK4819 | 18 - 660 | 840 - 1300 | features, RX table, TX table; 2.6-3.6 V | DS |
| BK4819 Datasheet v1.0 (2021, NDA) [S0461 p.2, p.12-13] | BK4819 | 18 - 620 | 840 - 1200 (front page) / 840 - 1240 (RX and TX tables) | the same document is internally inconsistent; 3.0-3.6 V | DS / CONFLICT ([C002](../conflicts.md#c002)) |
| BK4829 Datasheet DS-BK4829-E01 V1.0 (2023) [S0275 p.4, p.13-14] | BK4829 | 18 - 580 | 760 - 1160 | features, RX and TX tables | DS |
| Sunrise Digit BK4829 product page [S0283] | page says BK4829 | 18 - 660 | 840 - 1300 | text is the 2018 BK4819 feature list pasted under a BK4829 title (body still says "BK4819" and 2.6 V) | CONFLICT ([C002](../conflicts.md#c002)) |
| Beken product page quoted by AFIK evidence log [S0132 docs/hardware-evidence.md#L694-L705] | BK4819 | 18 - 620 | 840 - 1200 | the author notes it differs from the Rev.1.0 PDF | CONFLICT ([C002](../conflicts.md#c002)) |
| D10S docs, enforcing the BK4829 datasheet [S0237 docs/bk4829-rf-limits.md] | BK4829 | 18 - 580 | 760 - 1160 | rejects 580-760 and >1160 | DS (restated) |
| armel/egzumer K5/K1 firmware tables [S0003 frequencies.c#L22-L28] [S0005 App/frequencies.c#L22-L28] | K5 (BK4819) and K1 (BK4829) | 18 - 630 | 840 - 1300 | code comment says "760MHz ~ 1300MHz" but the table says 840 | SINGLE lineage |
| Stock UV-K5 firmware limits (QS original band table) [S0003 frequencies.c#L33-L36] | BK4819 | 50 - 600 | (same table) | radio-level limit, not chip | SINGLE |
| armel discussion, K1 firmware vs datasheet [S0430] | BK4829 | firmware 18 - 630, DS 18 - 580 | firmware 840 - 1300, DS 760 - 1160 | maintainer confirms the firmware limits came from BK4819-era values | SINGLE |
| K10 Pro frequency gate [S0095 v7/board/bk4829.c#L217-L221] | BK4829 | 18 - 630 | 840 - 1300 | software gate; stock calibration bands cover 25 - 580 MHz in seven segments | SINGLE |
| uvk6-reborn BK4829 profile [S0129 src/drivers/bk48x9/bk4829.c#L6-L12] | BK4829 | 18 - 660 | 760 - 1300 | "extended" tuning limits kept on purpose | SINGLE |
| RT-470X stock RE [S0070 docs/bk4819.md#L159] | BK4819 | 18 - 660 | 840 - 1300 (app accepts up to 1000) | quotes the 2018 datasheet | SINGLE |

Measured behaviour (anecdotal, one unit): a BK4829 receiver measured with a signal generator gave minimum
discernible signal -102 dBm at 1000 MHz, -77 dBm at 1160 MHz and 1200 MHz, and nothing at 1225 MHz, against about
-70 dBm at the top end on a BK4819 unit; the same thread reports that sweeping a spectrum analyzer up through the
580-760 gap with the UP key lands on signals above the gap. [S0430] (SINGLE, no calibration, no stated front end; INFER: the high-band top end on BK4829 is
limited near the datasheet's 1160 MHz)

**Resolution for drivers (see [conflicts.md](../conflicts.md#c002), "RF coverage"):** treat the numbers of the datasheet
for the actual chip as the guaranteed coverage: BK4819 18-660 / 840-1300 (Rev.1.0) or 18-620 / 840-1200 (2021),
BK4829 18-580 / 760-1160. Anything outside is board-dependent and unspecified. No source documents what the
synthesizer does inside the gap.

### Why the upper limits drop on BK4829 (arithmetic, INFER)

REG_3E "band selection threshold" is documented as VCO maximum frequency / 96 / 640. [S0466 p.14] [S0486 p.21] (DS)
Computing the VCO ceiling implied by the values firmware writes:

| REG_3E | Decimal | VCO max = value x 96 x 640 | Where | Conf. | Sources |
|---|---|---|---|---|---|
| 0x8E6A | 36458 | 2 239.98 MHz | datasheet reset value (both chips) | DS | [S0466 p.14, p.26] [S0486 p.21, p.39] |
| 0xA037 | 41015 | 2 519.96 MHz (= 4 x 630 MHz) | K5 stock, RT-470X, nicFW890 init | MULTI | [S0001 driver/bk4819.c#L64] [S0070 docs/bk4819.md#L71] [S0235 nicfw/bk4819/bk4819.h#L35] |
| 0xAAAA | 43690 | 2 684.31 MHz | Beken reference init ("415~650M" comment); RT-890 firmware tests the stored threshold against this value to pick a filter GPIO | SINGLE | [S0086 src/bk_driver.c#L63-L64] [S0225 driver/bk4819.c#L363-L371] |
| calibration word | - | board-specific | RT-890 stock writes a per-unit value read from flash | SINGLE | [S0225 driver/bk4819.c#L221] |
| 0x94C6 | 38086 | 2 340.00 MHz | K1/K5v3 stock, RT-950 Pro stock, K10 Pro | MULTI | [S0005 App/driver/bk4829.c#L182] [S0046 openocd/fw_annotated.c#L1913, L19423] [S0084 drivers/bk4829/src/lib.rs#L122-L131] [S0096 src/drivers/bk4829.c#L204] |

Observation: the stock BK4819 constant is exactly 4 x 630 MHz (and 2 x 1260), the stock BK4829 constant is 2 340 MHz;
BK4829 upper band edges (580, 1160) are 4 x 580 and 2 x 1160 = 2 320 MHz, just under that ceiling. The divider ratios are not stated by any
source (only "integer Ndiv"), so this is a plausibility argument, not a documented mechanism. (INFER)

## Intermediate frequency and IF selector

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Architecture | digital low-IF image-reject receiver, no external SAW | DS | [S0455 p.3] [S0275 p.7] |
| BK4819 REG_3D IF select (default 0x2AAB) | 0 = zero IF; 0x2AAB 8.46 kHz; 0x4924 7.25 kHz; 0x6800 6.35 kHz; 0x871C 5.64 kHz; 0xA666 5.08 kHz; 0xC5D1 4.62 kHz; 0xE555 4.23 kHz; doubled when REG_43[5] = 1 | DS | [S0466 p.14] |
| BK4829 register table | has **no REG_3D definition**; lists default REG_3D = 0x0000 and REG_1D = 0x2AAB (the BK4819's REG_3D reset) | DS | [S0486 p.38-39] |
| BK4829 firmware practice | K1/K5v3 and K10 Pro write REG_3D = 0x2AAB for FM/AM and 0 for USB (zero IF), and stock-derived init also writes REG_1D = 0xE555 | SINGLE lineage / MULTI for 0x3D use | [S0005 App/radio.c#L1207] [S0095 v7/board/bk4829.c#L324] [S0005 App/driver/bk4829.c#L178] [S0084 drivers/bk4829/src/lib.rs#L122-L131] |
| BK4819 firmware practice | K5 firmware writes REG_3D = 0 (USB) else 0x2AAB; same on fagci-mod | SINGLE lineage | [S0003 radio.c#L847] [S0081 driver/bk4819.c#L354] |

Open: whether BK4829 REG_1D is the new IF selector (its reset value equals BK4819's REG_3D reset, and the table has no
REG_3D) while REG_3D still has an effect in K1 firmware. The register pages are owned by other workers; flagged in the lead list. (unresolved)

## Reference clock (crystal)

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Default / required crystal | 26 MHz, parallel resonant, +/-2.5 ppm over temperature; same oscillator also clocks the digital part | DS | [S0455 p.4-5] [S0461 p.7-9] [S0275 p.8-10] |
| Supported crystals | 26, 25.6, 13, 12.8, 19.2, 38.4 MHz (call `RF_SetXtal`); default 26 MHz | DS | [S0463 p.36] [S0027 p.29] |
| Hardware seen | schematic in the K5v3/K1 firmware pack shows a 4-pin 26 MHz oscillator part (pins VR1/GND/FOUT/VCC) next to the chip; the RT-950 Pro RF schematic shows a 4-pin 26 MHz oscillator with enable pin; the K1 teardown also finds a 26 MHz clock near the chip | SINGLE each | [S0523 p.1] [S0524 p.1] [S0440] |
| Load capacitance | C_load = C1' x C2' / (C1' + C2'), C1' = C1 + Cvar + Cpar, C2' = C2 + Cpar, Cpar about 1 pF | DS | [S0455 p.5] [S0461 p.9] [S0275 p.10] |

### REG_3B / REG_3C crystal registers

| Register | Bits | Meaning | Reset | Conf. | Sources |
|---|---|---|---|---|---|
| REG_3B | 15:0 | crystal frequency, low 16 bits, **5 Hz per LSB** | 0x5880 | DS | [S0466 p.14] [S0486 p.21] |
| REG_3C | 15:8 | crystal frequency, high 8 bits | 0x4F | DS | [S0466 p.14] [S0486 p.21] |
| REG_3C | 7:6 | crystal mode: 00 = 13 MHz, 01 = 19.2 MHz, 10 = 26 MHz, 11 = 38.4 MHz | 0b10 | DS | [S0466 p.14] [S0486 p.21] |

Check (derived): {REG_3C[15:8], REG_3B} = 0x4F5880 = 5 200 000; x 5 Hz = 26 000 000 Hz. REG_3C resets to 0x4F88.
Reset values of REG_3B and REG_3C: 0x5880 and 0x4F88. [S0466 p.26] [S0486 p.39] (DS)

Vendor reference values for other crystals (Beken reference code; each pair also re-checks as crystal Hz / 5):

| Crystal | REG_3B | REG_3C | Other writes in the same routine | Check (hi byte:REG_3B x 5 Hz) | Conf. | Sources |
|---|---|---|---|---|---|---|
| 26 MHz | 0x5880 (reset) | 0x4F88 (reset) | none | 0x4F5880 x 5 = 26 000 000 | DS | [S0466 p.26] |
| 13 MHz | 0xAC40 | 0x2708 | REG_40 \|= deviation, REG_41 = 0x81C1, REG_3D = 0x3555 | 0x27AC40 x 5 = 13 000 000 | SINGLE | [S0086 src/bk_driver.c#L548-L592] |
| 12.8 MHz | 0x1000 | 0x2708 | REG_41 = 0x81C1, REG_3D = 0x3555 | 0x271000 x 5 = 12 800 000 | SINGLE | [S0086 src/bk_driver.c#L548-L592] |
| 19.2 MHz | 0x9800 | 0x3A48 | REG_41 = 0x81C2, REG_3D = 0x2E39 | 0x3A9800 x 5 = 19 200 000 | SINGLE | [S0086 src/bk_driver.c#L548-L592] |
| 25.6 MHz | 0x2000 | 0x4E88 | none | 0x4E2000 x 5 = 25 600 000 | SINGLE | [S0086 src/bk_driver.c#L548-L592] |
| 38.4 MHz | 0x3000 | 0x75C8 | REG_41 = 0x81C5, REG_3D = 0x261C | 0x753000 x 5 = 38 400 000 | SINGLE | [S0086 src/bk_driver.c#L548-L592] |

Tone/CTCSS/scrambler coefficient families change with the crystal: x10.32444 (tone words) and x20.64888 (CTCSS words)
for the 13/26 MHz family; x10.48576 and x20.97152 for 12.8/19.2/25.6/38.4 MHz. [S0463 p.8, p.13] [S0027 p.5, p.9] (DS)

### Frequency trim (crystal error correction)

REG_3B is a signed trim around its reset value 22 656 (0x5880): one step = 5 Hz = about 0.192 ppm at 26 MHz.

| Method | Detail | Conf. | Sources |
|---|---|---|---|
| Stock K5 (BK4819): write REG_3B = 22656 + trim | trim is a signed 16-bit calibration value stored in EEPROM at 0x1F88; firmware accepts -1000..+1000, otherwise 0 (about +/-5 kHz at 26 MHz, +/-192 ppm); REG_3C is not written | MULTI | [S0001 board.c#L735-L752] [S0003 settings.c#L315-L333] [S0002 settings.c#L419-L425] |
| Stock K1/K5v3 (BK4829): write REG_3B = (calibration word + 0x5880) mod 0x10000 | same scheme on the BK4829, value from the stock calibration block | SINGLE (stock RE) | [S0046 openocd/fw_annotated.c#L3903] [S0046 openocd/fw_annotated.c#L3942] [S0005 App/settings.c#L610-L640] |
| armel K1 CW apps | user trim in REG_3B steps (+14 steps = +2.69 ppm default) on top of the stored value | SINGLE | [S0005 App/apps/cwkeyer/cwkeyer_app.c#L87-L92] |
| Ferrite RT-950 | never writes REG_3B; reads it back before TX to verify the chip holds the start-up value | SINGLE | [S0083 manual/15-transmitting.md#L67] [S0083 manual/15-transmitting.md#L205] |
| Scale the frequency word instead (RT-470X stock) | f' = f -/+ f x table[idx] / 10 000 000 with a 17-entry table of 0..40 (x 1e-7) per step, idx 8 = none | SINGLE | [S0070 docs/bk4819.md#L145-L158] |
| Scale the frequency word (RT-950 OEM 0.29) | word' = word -/+ (word / 100) x \|cal\| / 435 500 (signed cal) | SINGLE | [S0214 source/custom/voice_tx_values.hpp#L24-L40] |
| Scale the frequency word (nicFW890) | word' = word + ((word >> 17) x trim) >> 9, trim signed 16-bit; applied in both RX and TX | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L131-L138] |
| Per-band additive offset (RT-890 OEFW) | word = f - 32768 + band offset from calibration flash | SINGLE | [S0225 driver/bk4819.c#L294-L300] |
| Spur avoidance (nicFW890) | if the word is an exact multiple of 2 600 000 (26 MHz harmonic) add 1000 (10 kHz) before programming | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L131-L138] |

## Front-end switching tied to frequency (board-level)

The chip does not choose the external LNA/filter. Radios use GPIO outputs (REG_33) to switch VHF/UHF RX paths.
K5/K1 firmware: word < 28 000 000 (280 MHz) selects the VHF LNA GPIO, else UHF; same boundary in K10 Pro, fagci K1/uvk6-reborn.
[S0001 driver/bk4819.c#L377-L389] [S0005 App/driver/bk4829.c#L890-L905] [S0095 v7/board/bk4829.c#L254-L257] [S0129 src/drivers/bk48x9/bk48x9.h#L13-L14] (MULTI within one hardware family)
RT-950 Pro switches paths at 70 MHz and 280 MHz and also drives a relay. [S0147 Source/radio.c#L216-L228] (SINGLE)
Stock K1 calibration is organised in seven frequency segments (25-76, 108-136, 136-174, 174-350, 350-400, 400-470, 470-580 MHz). [S0095 v7/board/bk4829.c#L223-L227] (SINGLE)

## Tuning sequences

REG_30 bit 15 ("VCO calibration enable") is the retrigger: a 0 -> 1 transition recalibrates the VCO for the new
frequency. [S0466 p.9] [S0463 p.25] (DS) [S0084 drivers/bk4829/src/lib.rs#L356-L357] (SINGLE, wording of the Ferrite driver)

Register values written and the order each implementation uses to retune for receive:

| Implementation (chip) | Sequence | Conf. | Sources |
|---|---|---|---|
| Beken reference code (BK4819) | REG_38, REG_39; then RX on: REG_37 = 0x1F0F, REG_30 = 0x0000, REG_30 = 0xBFF1 | SINGLE (vendor-style) | [S0086 src/bk_driver.c#L130-L135, L392-L406] |
| Stock UV-K5 (BK4819) | REG_38, REG_39, squelch setup, REG_37 = 0x1F0F, REG_30 = 0, REG_30 = 0xBFF1, then front-end GPIO | SINGLE (DualTachyon lineage) | [S0001 driver/bk4819.c#L321-L325, L346-L375] [S0001 radio.c#L519-L524] |
| egzumer spectrum / scanning (BK4819) | REG_38, REG_39, front-end GPIO; read REG_30; write REG_30 = 0; write the saved REG_30 back (no REG_37 write) | SINGLE lineage | [S0003 app/spectrum.c#L257-L265] |
| uvk6-reborn (both chips) | REG_38/39 (skipping an unchanged half); read REG_30; "precise" = write the chip's restart value (BK4819: 0x0200, BK4829: 0), "fast" = write REG_30 with bit 15 cleared; write REG_30 back | SINGLE lineage | [S0129 src/drivers/bk48x9/common.c#L129-L162] [S0129 src/drivers/bk48x9/bk4819.c#L12] [S0129 src/drivers/bk48x9/bk4829.c#L18] |
| RT-470X stock (BK4819) | REG_37 = 0x1F0F, REG_30 = 0, REG_38/39, ..., REG_30 = 0x0200 (wide only) then 0xBFF1 | SINGLE | [S0070 docs/bk4819.md#L95-L109, L120] |
| nicFW890 (BK4819) | REG_30 = 0, REG_39, REG_38, REG_30 = 0xBFF1 (AF DAC on) or 0xBDF1 (AF DAC off) | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L115-L149] |
| Kezii/rQuansheng spectrum (BK4819) | set frequency, REG_30 = 0, REG_30 = saved value, wait 200 us default, then wait for the glitch indicator | SINGLE (K5-lineage port) | [S0116 cross/rquansheng/src/spectrum.rs#L100-L118] |
| Stock K1/K5v3 (BK4829) | REG_38, REG_39 ...; RX: REG_37 = 0x9F1F, REG_30 = 0, REG_30 = 0xBFF1 | SINGLE (stock RE) | [S0046 openocd/fw_annotated.c#L19508-L19524, L19594-L19603] [S0005 App/driver/bk4829.c#L855-L880] |
| K10 Pro (BK4829) | full tune: REG_38, REG_39, REG_37 = 0x9F1F, REG_30 = 0, REG_30 = 0xBFF1, read back REG_38/39; fast sweep (same band): REG_38, REG_39, REG_30 = 0, REG_30 = 0xBFF1 | SINGLE | [S0095 v7/board/bk4829.c#L251-L282] |
| RT-950 Pro stock (BK4829) | REG_38, REG_39, REG_30 = 0x0200, ~50 us, REG_30 = 0xBFF1 | MULTI (RT-950 stock RE x2) | [S0084 drivers/bk4829/src/lib.rs#L343-L369] [S0096 src/drivers/bk4829.c#L301-L309] |
| nicAI950 (BK4829) | REG_39, REG_38; TX: then REG_30 = 0xC1FE, 2 ms wait | SINGLE | [S0147 Source/radio.c#L268-L272] |

So the two-step retrigger exists in two forms. Both were found on stock firmware, which supports treating either as valid: 0 first (K5, K1, K10 Pro), or 0x0200 first
(RT-470X, RT-950 Pro; 0x0200 = only the AF DAC enable bit set per the REG_30 table). [S0070 docs/bk4819.md#L95-L109] [S0084 drivers/bk4829/src/lib.rs#L143-L153] (MULTI, different devices)

TX retune order seen in K5 stock: REG_38, REG_39, prepare TX (REG_37 = 0x1D0F, REG_52, REG_30 = 0, REG_30 = 0xC1FE),
10 ms wait, front-end filter GPIO, PA enable, 5 ms, PA bias, 10 ms. [S0001 radio.c#L660-L681] [S0001 driver/bk4819.c#L526-L538] (SINGLE)

## Settling and dwell

| Value | Context | Conf. | Sources |
|---|---|---|---|
| < 0.3 ms | datasheet: synthesizer settles on power-up or channel change | DS | [S0455 p.4] [S0461 p.7] [S0275 p.8] |
| ~50 us between the two REG_30 writes | RT-950 stock (BK4829) | MULTI | [S0084 drivers/bk4829/src/lib.rs#L45-L47] [S0096 src/drivers/bk4829.c#L57-L72] |
| 200 us | Kezii spectrum default settle after retrigger | SINGLE | [S0116 cross/rquansheng/src/spectrum.rs#L14-L23] |
| poll REG_63 low byte until < 255, 100 us per poll | egzumer spectrum (glitch register as "settled" indicator) | SINGLE | [S0003 app/spectrum.c#L315-L322] |
| discard first RSSI after a tune | K1/K5 spectrum and scanners | MULTI within one lineage | [S0237 docs/bk4829-upstream-evidence.md#L22] [S0237 src/radio/bk4829_scanner_adapter.c#L65-L72] |
| 10-20 ms after retune; 70 ms watch dwell | RT-950 Pro stock scan/watch/scope, as measured by Ferrite | SINGLE | [S0083 manual/21-scope.md#L41] [S0083 manual/14-scanning.md#L62, L88] |
| 30 ms RX settle (software constant); 2 ms wake | RT-950 OEM-based firmware | SINGLE | [S0214 source/custom/voice_rx.hpp#L34-L36] |
| 2 ms after REG_30 = 0xC1FE; 10 ms before and 5 ms after it in nicFW890; 10 ms / 5 ms / 10 ms steps in K5 stock | TX key-up | SINGLE each | [S0147 Source/radio.c#L359-L364] [S0235 nicfw/bk4819/bk4819.c#L374-L390] [S0001 radio.c#L672-L681] |

Honest reading: only the < 0.3 ms figure is vendor; dwell times in the 10-70 ms range are application choices that include
squelch/AGC settling, not synthesizer lock alone. [S0132 docs/hardware-evidence.md#L739-L753] (SINGLE; author's own caveat)

## Frequency counter (read-back of an external RF frequency)

REG_32[0] enable, REG_32[15:14] gate time (0.2 / 0.4 / 0.8 / 1.6 s), REG_0D[15] busy, result = (REG_0D[10:0] << 16 | REG_0E) in 10 Hz
units, input needs > -40 dBm on LNAIN. [S0463 p.37] [S0027 p.30] (DS) Details belong to the scan feature page.

## Open questions

- What the chip does when tuned inside the BK4829 580-760 MHz gap or above 1160 MHz (undocumented; anecdotal reports only).
- The real role of REG_1D vs REG_3D as IF selector on BK4829.
- Whether 0x0200-then-0xBFF1 vs 0-then-0xBFF1 differ in VCO-calibration quality or lock time (both used by stock firmware).
- Exact divider ratios behind REG_3E.

See also (source conflicts): [C003](../conflicts.md#c003) Frequency word units on BK4829; [C004](../conflicts.md#c004) Band-pass constant for a 38.4 MHz crystal (0x261C vs 0x271C).
