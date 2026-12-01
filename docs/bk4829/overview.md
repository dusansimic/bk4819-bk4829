# BK4829: overview

Beken BK4829: the successor/variant of the [BK4819](../bk4819/overview.md) used in newer handhelds (Quansheng UV-K1, UV-K5 V3 / K6 V3,
UV-K10 Pro, Radtel RT-950 Pro). Same architecture, same package, same bus; datasheet limits differ. Register-level and behavioural
differences are collected in [diff-vs-bk4819.md](diff-vs-bk4819.md). Companion pages: [pinout](pinout.md), [electrical](electrical.md),
[serial bus](../common/serial-bus.md), [frequency synthesis](../common/frequency-synthesis.md), [power and reset](../common/power-and-reset.md).

## Summary

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Function | half-duplex TDD FM transceiver with on-chip FSK modem; same low-IF architecture as BK4819 | DS | [S0275 p.4-8] |
| Coverage | **18-580 MHz and 760-1160 MHz** | DS | [S0275 p.4, p.13-14] |
| Channel spacing | 12.5 / 25 / 6.25 / 20 kHz | DS | [S0275 p.4] |
| TX output | on-chip PA, programmable -5 to +8 dBm | DS | [S0275 p.4, p.8, p.14] |
| Supply | 3.0-3.6 V | DS | [S0275 p.4, p.12] |
| Operating temperature | -40 to +105 C (ordering code BK4829QN32A) | DS | [S0275 p.12, p.26] |
| Control | 3-wire bus, up to 8 MHz; same frame and timing as BK4819 | DS | [S0275 p.4, p.11, p.14-15] |
| Reference | 26 MHz crystal (default) | DS | [S0275 p.8-9] |
| Package | QFN32 4 x 4 mm | DS | [S0275 p.4, p.19-20] |
| Chip ID | REG_00 reads 0x4829 (the register table prints "48x9") | MULTI | [S0084 drivers/bk4829/src/wire.rs#L34-L35] [S0095 v7/board/bk4829.c#L180] [S0147 Source/radio.c#L172-L181] [S0486 p.38] |
| Signalling | CTCSS with tail detect, 23/24-bit DCS, DTMF and programmable dual tone, SELCALL, FSK modem, scrambler, VOX, RSSI, TX/RX audio level, frequency scan | DS | [S0275 p.4] |
| Current | RX 49 mA, TX 43 mA, power down 30 uA | DS | [S0275 p.12] |

## What differs from BK4819 at datasheet level

| Parameter | BK4819 2018 | BK4819 2021 | BK4829 | Sources |
|---|---|---|---|---|
| Low band / high band (MHz) | 18-660 / 840-1300 | 18-620 / 840-1200 | 18-580 / 760-1160 | [S0455 p.1] [S0461 p.2] [S0275 p.4] |
| VDD | 2.6-3.6 V | 3.0-3.6 V | 3.0-3.6 V | [S0455 p.6] [S0461 p.11] [S0275 p.12] |
| Operating temperature | -30...85 C | -30...85 C | -40...105 C | [S0455 p.6] [S0461 p.11] [S0275 p.12] |
| RX / TX / power-down current | 42 / 34 mA / 200 uA | 46 / 38 mA / 300 uA | 49 / 43 mA / 30 uA | [S0455 p.7] [S0461 p.12] [S0275 p.12] |
| TX power range | -24...+7 dBm | -5...+8 dBm | -5...+8 dBm | [S0455 p.3] [S0461 p.7] [S0275 p.8] |
| REG_37 layout | PLL LDO select/bypass, DSP enable at bit 2 | | DSP enable at bit 15, ANA/RF/VCO LDO enable bits 4:2, "dac_drv2_en" at bit 8 | [S0466 p.13-14] [S0486 p.20-21] |
| IF-select register | REG_3D (default 0x2AAB) | | table has no REG_3D; REG_1D default 0x2AAB, REG_3D default 0 | [S0466 p.14, p.26] [S0486 p.38-39] |

(Full per-register differences, e.g. REG_28/29, REG_43, REG_4E, REG_68 scale, are in the diff page and register pages.)

## Datasheet-level facts shared with BK4819 (identical text)

Functional description, receiver, transmitter, synthesizer (Ndiv x (f_wanted - f_IF) in RX, Ndiv x f_wanted in TX, < 0.3 ms settling),
matching (C1 100 pF), crystal (26 MHz, +/-2.5 ppm, same load-capacitance formula), SPI chapter and timing table, RX/TX characteristic lists. [S0275 p.6-11, p.13-15] (DS)

## Where it is used

| Product | Host MCU | Notes | Conf. | Sources |
|---|---|---|---|---|
| Quansheng UV-K1, UV-K5 V3 | PY32F071; CSN PF9, SCL PB8, SDA PB9 | armel K1 firmware, stock firmware RE | SINGLE | [S0005 App/driver/bk4829.c#L31-L33] [S0046 openocd/fw_annotated.c#L19389-L19391, L19423] [S0440] |
| UV-K10 Pro | PY32F071; SCK PF5, SDIO PF6, CS PF9 | probe reads REG_00 = 0x4829 | SINGLE | [S0095 v7/board/bk4829.c#L10-L20, L169-L182] |
| Radtel RT-950 Pro (two chips) | AT32F403A; shared SCK/SDA, one select per chip | one chip awake at a time | SINGLE | [S0096 src/drivers/bk4829.c#L1-L13] [S0083 manual/33-power-battery.md#L45] |

## Documents

| Id | Document | Date | Content used here |
|---|---|---|---|
| S0275 | BK4829 Datasheet DS-BK4829-E01 V1.0 | 2023-05-26 | pins, electrical, SPI |
| S0486 | BK4829 Registers Table DRT01-230605-C01 V1.0 | 2023-06-05 | register map and reset values (printed footer 2021-2023, in Chinese company name) |
| S0283 | Sunrise Digit BK4829 / BK4829N chip page | web | text is the BK4819 2018 feature list (18-660/840-1300, 2.6 V); also shows "BK4829N" as a sibling part |
| S0430 | armel discussion #805 | 2026-11 | measured MDS and the band-limit discussion |
| S0440 | jh4vaj UV-K1 teardown | 2026-08 | pin 15 = RF_IN, pin 17 = PAOUT, 26 MHz clock |

## Caveats

- The BK4829 register table shares several values with the BK4819 table (it prints REG_00 as "48x9"), so "reset value" columns in it are weak evidence for the BK4829 silicon. [S0486 p.38] (DS; INFER)
- The Sunrise product page for the BK4829 is a copy of the BK4819 2018 text (see [frequency-synthesis](../common/frequency-synthesis.md#band-ranges-and-conflicts)). [S0283] (CONFLICT ([C002](../conflicts.md#c002)))
- Firmware for K1/K5v3 keeps BK4819-era frequency limits (18-630, 840-1300) even though the BK4829 datasheet guarantees less. [S0430] [S0005 App/frequencies.c#L22-L28] (SINGLE)

See also (source conflicts): [C001](../conflicts.md#c001) SPI read/write bit polarity claim (RT-950 Pro driver); [C057](../conflicts.md#c057) "BK4829 Registers Table is the BK4819 table relabelled".
