# BK4819: overview

Beken BK4819 "Analog Two Way Radio IC": a single-chip half-duplex FM transceiver (RF front end, synthesizer, ADC/DAC and
a DSP for audio, tones and FSK) controlled over a three-wire serial bus. Used in the Quansheng UV-K5 / K6 family and
several other handhelds. Companion pages: [pinout](pinout.md), [electrical](electrical.md),
[serial bus](../common/serial-bus.md), [frequency synthesis](../common/frequency-synthesis.md),
[power and reset](../common/power-and-reset.md), [BK4829 diffs](../bk4829/diff-vs-bk4819.md).

## Summary

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Function | half-duplex TDD FM transceiver, low-IF image-reject receiver, on-chip FSK modem | DS | [S0455 p.1, p.3] |
| Coverage | 18-660 and 840-1300 MHz (2018 datasheet); 18-620 and 840-1200 MHz (2021 datasheet) | DS / CONFLICT ([C002](../conflicts.md#c002)) | [S0455 p.1] [S0461 p.2] ; see [frequency-synthesis](../common/frequency-synthesis.md#band-ranges-and-conflicts) |
| Channel spacing | 12.5 / 25 / 6.25 / 20 kHz | DS | [S0455 p.1] [S0463 p.39] |
| TX output | on-chip 7 dBm PA; programmable -24 to +7 dBm (2018) or -5 to +8 dBm (2021) | DS / CONFLICT ([C007](../conflicts.md#c007)) | [S0455 p.1, p.3] [S0461 p.7] |
| Supply | 2.6-3.6 V (2018) or 3.0-3.6 V (2021) | DS / CONFLICT ([C006](../conflicts.md#c006)) | [S0455 p.1, p.6] [S0461 p.2, p.11] |
| Control | 3-wire bus (SCK, SCN, SDATA), up to 8 MHz clock; 7-bit register address, 16-bit registers | DS | [S0455 p.1, p.6, p.9] |
| Reference | 26 MHz crystal (also supports 13, 12.8, 19.2, 25.6, 38.4 MHz) | DS | [S0455 p.5] [S0463 p.36] |
| Package | QFN 4 x 4 mm, 32 pins (documents show a 20-pin drawing title on the cover page of the 2018 DS; the pin table lists 32) | DS | [S0455 p.1, p.10-11, p.13] |
| Chip ID | REG_00 reads 0x4819 | DS (register table) / SINGLE (read in firmware) | [S0466 p.25] [S0079 src/main.c#L1790] |
| Signalling | CTCSS (tone receiver with tail detect), 23/24-bit DCS, DTMF + programmable dual tone, SELCALL + programmable single tone, FSK modem (F2D, F1W), frequency-inversion scrambler, VOX | DS | [S0455 p.1] |
| Measurement | RSSI, TX audio level, RX audio level, frequency scan (2021+) | DS | [S0455 p.1] [S0461 p.2] |

## Architecture (datasheet)

- **Receiver**: LNA (differential, single-ended input) -> quadrature mixer -> channel filter -> VGA -> sigma-delta ADC ->
  DSP (second down-conversion, demod, audio). AGC acts on LNA and VGA gain. No external SAW filter. [S0455 p.2-3] (DS)
- **Transmitter**: single-ended buffer plus PA driver, saturated (FM is constant-envelope). Power programmable over the
  bus; the PA bias is also available on pin VRAMP (0-3.2 V programmable, REG_36[15:8]). [S0455 p.3] [S0461 p.7, p.16] [S0463 p.29] (DS)
- **Synthesizer**: shared RX/TX; VCO, fractional-N divider, PFD, charge pump, loop filter. FM modulation is done in the PLL in TX. RX locked
  frequency = Ndiv x (f_wanted - f_IF); TX = Ndiv x f_wanted. Channel selection by programming the fractional-N through the bus; settles < 0.3 ms. [S0455 p.4] (DS)
- **Block diagram items** (functional diagram): FSK modulator, compressor, emphasis, scrambler, CTCSS/CDCSS generation, PLL modulator,
  DAC, ADC, squelch, RSSI, VOX, descrambler, FSK demodulator, expander, CDCSS/SELCALL/DTMF detectors, AGC, 26 MHz oscillator, SPI. [S0455 p.2] (DS)
- **External parts** needed: 26 MHz crystal, simple input and output matching, a few SMD capacitors for decoupling and DC blocking.
  Input DC-block capacitor C1: 4.7 pF (2018 DS) or 100 pF (2021 DS); L1 not fitted; PIN 15 sits at about 0 V in RX. [S0455 p.2, p.4] [S0461 p.8] (DS / CONFLICT ([C009](../conflicts.md#c009)))

## Where it is used

| Product | Host MCU | Notes | Conf. | Sources |
|---|---|---|---|---|
| Quansheng UV-K5 / K6 (original) | DP32G030, SCN PC0 / SCL PC1 / SDA PC2 | the reference radio of the DualTachyon-lineage firmwares | SINGLE | [S0001 driver/gpio.h#L52-L54] [S0001 driver/bk4819.c#L33-L68] |
| Radtel RT-890 | AT32F421, bus on GPIOB | OEFW / nicFW890 | SINGLE | [S0225 driver/bk4819.c#L104-L141] [S0235 nicfw/bk4819/bk4819.c#L1-L80] |
| Radtel RT-470X | AT32F4 (108 MHz), SCK PA2 / SDA PA3 / SCN PC13 | stock firmware reverse-engineered | SINGLE | [S0070 docs/bk4819.md#L14-L31] |
| Radtel RT-860 | PY32F040, SCK PC13 / CS PC14 / SDATA PC15 | third-party firmware notes; reads REG_00 = 0x4819 | SINGLE | [S0079 AGENTS.md#L5-L13] [S0079 src/main.c#L1783-L1790] |

(The K5 board uses BK4819 pin names with GPIO numbering as in the 2018 datasheet; see [pinout](pinout.md#gpio-numbering-conflict).)

## Documents (all PDFs in the corpus)

| Id | Document | Date | Content used here |
|---|---|---|---|
| S0455 | BK4819 Datasheet Rev.1.0 (Beken) | 2018 cover, history says 2020/8/18 | features, pins, electrical, SPI |
| S0461 | BK4819 Datasheet v1.0 (NDA) | 2021 | same chapters, revised limits |
| S0463 | BK4819 Technical Reference Manual V1.0 | 2022-03-21 | per-function register recipes, REG_37 etc. |
| S0027 | BK4819 Application Note v1.0 | 2021-09-18 | same chapters as the TRM (Chinese text); code snippets |
| S0466 | BK4819 Registers V1.1 (REG-BK4819-E02) | 2022-05-05 | register table and reset values |
| S0454 / S0471 | "BK4819 V3" register lists | 2020-12-18 / 2021-01-20 | earlier revisions; REG_38-REG_3E text identical; mention "for BK4819v3" in a few fields |

Revision notes: the 2018 datasheet history says "Rev.1.0 Initial Release 2020/8/18" while the cover says 2018; the 2021 datasheet
changed band limits, supply minimum, TX power range and current figures (see [electrical](electrical.md)). [S0455 p.1, p.21] [S0461 p.2] (DS)
The V1.1 register table changed REG_1E/REG_1F defaults and added REG_33[8]. [S0466 p.27] (DS)

## Register space

7-bit addresses 0x00-0x7F, 16-bit registers; reset values for the defined ones are in [S0466 p.25-26] (DS). Register pages
live in [registers/](registers/). Registers relevant to this page set: REG_00 (reset), REG_30 (RX/TX chains), REG_37 (supplies),
REG_38/39 (frequency), REG_3B/3C (crystal), REG_3D (IF), REG_3E (band threshold), REG_33-35 (GPIO). [S0466 p.4-14] (DS)

## Not documented / caveats

- Exact silicon revisions fitted to each radio are unknown; firmware refers to "BK4819" only.
- Datasheets disagree on coverage and supply (see electrical and frequency-synthesis pages).
- No datasheet documents AM, SSB, spectrum scan or "RAW" modes; these appear only as firmware tricks and belong to feature pages.
