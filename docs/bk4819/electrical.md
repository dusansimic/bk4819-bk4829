# BK4819: electrical characteristics

All numbers from Beken documents. Two datasheet revisions differ materially (2018 vs 2021); both are shown.
BK4829 equivalents: [bk4829/electrical.md](../bk4829/electrical.md). Power states and currents with firmware context:
[common/power-and-reset.md](../common/power-and-reset.md).

Column key: **2018** = BK4819 Datasheet Rev.1.0 [S0455]; **2021** = BK4819 Datasheet v1.0 [S0461]. Typical values at VDD = 3.3 V, 25 C unless stated. (DS)

## Summary

- Newer datasheet (2021) narrows frequency coverage, raises the minimum supply to 3.0 V, shifts the TX power range to -5...+8 dBm and raises
  current figures; treat the 2021 values as the later, more conservative specification (INFER: later revision; no change log in the PDFs).
- No datasheet gives separate numbers for the silicon "V3" label found in register documents.

## Absolute maximum ratings

| Parameter | Min | Typ | Max | Unit | Conf. | Sources |
|---|---|---|---|---|---|---|
| Supply voltage VDD | -0.3 | - | +3.6 | V | DS | [S0455 p.6] [S0461 p.11] |
| I/O pin voltage VIO | -0.3 | - | VDD + 0.3 | V | DS | [S0455 p.6] [S0461 p.11] |
| Storage temperature | -40 | 25 | 105 | C | DS | [S0455 p.6] [S0461 p.11] |

## Recommended operating conditions

| Parameter | 2018 min / typ / max | 2021 min / typ / max | Unit | Conf. | Sources |
|---|---|---|---|---|---|
| Supply voltage VDD | 2.6 / - / 3.6 | 3.0 / - / 3.6 | V | DS / CONFLICT ([C006](../conflicts.md#c006)) | [S0455 p.6] [S0461 p.11] |
| Operating temperature | -30 / 25 / 85 | -30 / 25 / 85 | C | DS | [S0455 p.6] [S0461 p.11] |

Footnotes (both revisions): operating temperature range depends mainly on the crystal, tolerance +/-2.5 ppm over the range; all min/max guaranteed across the recommended conditions;
the footnote "for QFN4x4 24-pin package, VDD range is 2.6-3.6 V" is retained in the 2021 text next to the 3.0 V figure. [S0455 p.6-7] [S0461 p.11] (DS)

## Current consumption

| Parameter | Condition | 2018 typ | 2021 typ | Unit | Conf. | Sources |
|---|---|---|---|---|---|---|
| RX supply current | RF_Rxon | 42 | 46 | mA | DS | [S0455 p.7] [S0461 p.12] |
| TX supply current | RF_Txon | 34 | 38 | mA | DS | [S0455 p.7] [S0461 p.12] |
| Power-down current | RF_Sleep | 200 | 300 | uA | DS | [S0455 p.7] [S0461 p.12] |
| Idle (after wake, REG_30 = 0) | TRM text | about 3 | about 3 | mA | DS | [S0463 p.23] [S0027 p.19] |
| Sleep range quoted in TRM/app note | text | 200-300 | 200-300 | uA | DS | [S0463 p.23] [S0027 p.19] |

## Receiver characteristics

Test conditions: 1) 12 dB SINAD; 2) first adjacent channel (12.5 kHz); 3) offset > 1 MHz; 4) ETSI EN 300 296-1 V1.4.1; 5) 1 kHz tone, 1.5 kHz deviation; 6) -50 dBm input. [S0455 p.8] [S0461 p.13] (DS)

| Parameter | Cond. | 2018 min / typ / max | 2021 min / typ / max | Unit | Sources |
|---|---|---|---|---|---|
| Operating frequency | - | 18-660, 840-1300 | 18-620, 840-1240 (tables) | MHz | [S0455 p.7] [S0461 p.12] |
| Sensitivity | 1, 4, 5 | -123 / -123 / -123 | -124 / -123 / - | dBm | [S0455 p.7] [S0461 p.12] |
| Adjacent-channel selectivity | 2, 4 | 68 / 68 / 68 | 68 / 68 / 68 | dB | [S0455 p.7] [S0461 p.12] |
| Blocking | 3, 4 | 82 / 85 / 85 | 82 / 84 / 85 | dB | [S0455 p.7] [S0461 p.12] |
| Intermodulation | 4 | 65.5 / 66 / 66 | 65.5 / 66 / 66 | dB | [S0455 p.7] [S0461 p.12] |
| Earpiece output level | 5 | - / 146 / - | - / 146 / - | mVrms | [S0455 p.7] [S0461 p.12] |
| SINAD (audio) | 5, 6 | 53 / 53 / 53 | 53 / 53 / 53 | dB | [S0455 p.7] [S0461 p.12] |
| Amplitude response | - | -3 / - / +3 | -3 / - / +3 | dB | [S0455 p.7] [S0461 p.12] |
| Audio noise floor | - | - / 81 / - | - / 81 / - | dBm (as printed) | [S0455 p.7] [S0461 p.12] |
| CTCSS sensitivity | - | - / -123 / - | same | dBm | [S0455 p.7] [S0461 p.12] |
| CTCSS response time | - | 75 / - / 125 | same | ms | [S0455 p.7] [S0461 p.12] |
| CTCSS frequency range | - | 62.5 / - / 250.3 | same | Hz | [S0455 p.7] [S0461 p.12] |
| CDCSS sensitivity / response | - | -123 dBm / 171 ms | same | - | [S0455 p.7] [S0461 p.12] |
| DCS code length / bit rate | - | 23 / - / 24 bit; 134.4 Hz | same | - | [S0455 p.7] [S0461 p.12] |
| SELCALL sensitivity / response | - | -123 dBm / 30 ms | same | - | [S0455 p.7] [S0461 p.12] |
| SELCALL frequency range | - | 400 / - / 3000 | same | Hz | [S0455 p.7] [S0461 p.12] |
| DTMF sensitivity / response | - | -123 dBm / 20 ms | same | - | [S0455 p.7] [S0461 p.12] |
| DTMF high / low band range | - | 1209-1633 / 697-941 | same | Hz | [S0455 p.7-8] [S0461 p.12] |
| MIC input impedance | - | not listed | 25 | k ohm | [S0461 p.13] |

Note: the 2021 RX table lists 840-1240 MHz while the same document's cover says 840-1200 MHz. [S0461 p.2, p.12] (CONFLICT ([C002](../conflicts.md#c002)))

## Transmitter characteristics

Conditions: 1) depends on output matching and register settings; 2) 1.5 kHz deviation; 3) at sensitivity level. [S0455 p.8] [S0461 p.13] (DS)

| Parameter | Cond. | 2018 min / typ / max | 2021 min / typ / max | Unit | Sources |
|---|---|---|---|---|---|
| Operating frequency | - | 18-660, 840-1300 | 18-620, 840-1240 | MHz | [S0455 p.8] [S0461 p.13] |
| Output power | 1 | -24 / 0 / +7 | -5 / - / +8 | dBm | [S0455 p.8] [S0461 p.13] |
| ACPR 1st adjacent | - | 68 / 69 / 69 | - / 68 / 69 | dBc | [S0455 p.8] [S0461 p.13] |
| ACPR alternate | - | 76 / 77 / 77 | - / 74 / 75 | dBc | [S0455 p.8] [S0461 p.13] |
| Microphone sensitivity | 2 | - / 12 / - | - / 11 / - | mV | [S0455 p.8] [S0461 p.13] |
| TX SINAD | 3 | - / 51 / - | - / 49 / - | dB | [S0455 p.8] [S0461 p.13] |

The 2018 text says output power is programmable "from -24 dBm to +7 dBm"; the 2021 text says "-5 dBm to +8 dBm". [S0455 p.3] [S0461 p.7] (CONFLICT ([C007](../conflicts.md#c007)))
The TRM's REG_36 PA-gain grid (PA Gain1 x PA Gain2, 3 bits each, reset 0b111) spans -24.3 dBm to +7.26 dBm: max 7.26 dBm at both fields 111, min -24.3 dBm at both 000. [S0463 p.29] (DS; supports the -24...+7 range of the 2018 text)

## SPI timing (3-wire interface)

Same numbers in datasheet 2018 and 2021, TRM and application note. [S0455 p.9] [S0461 p.14] [S0463 p.5-6] [S0027 p.3] (DS)

| Parameter | Symbol | Min | Typ | Max | Unit |
|---|---|---|---|---|---|
| SCK frequency | fSCK | 0 | - | 8 | MHz |
| SCK high time | tHIGH | 25 | - | - | ns |
| SCK low time | tLOW | 25 | - | - | ns |
| SDATA input, SCN to SCK rising setup | tS | 20 | - | - | ns |
| SDATA input to SCK rising hold | tHSDATA | 10 | - | - | ns |
| SCN input to SCK falling hold | tHSCN | 10 | - | - | ns |
| SCK falling to SDATA output valid | tCDV | 2 | - | 25 | ns |
| SCK falling to next SCK rising after address in | tNXT | 1 | - | - | us |
| SCK, SCN, SDATA rise/fall time | tR, tF | - | - | 10 | ns |

Protocol detail and implementation timing: [common/serial-bus.md](../common/serial-bus.md).

## Reference oscillator and synthesizer

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Crystal | 26 MHz default, parallel resonant, tolerance +/-2.5 ppm over temperature | DS | [S0455 p.4-5, p.7] [S0461 p.7-9] |
| Load capacitance formula | C_load = C1' C2' / (C1' + C2'); C1' = C1 + Cvar + Cpar; C2' = C2 + Cpar; Cpar about 1 pF | DS | [S0455 p.5] [S0461 p.9] |
| Synthesizer settling | < 0.3 ms on power-up or channel change | DS | [S0455 p.4] [S0461 p.7] |
| RX locked frequency | Ndiv x (f_wanted - f_IF) | DS | [S0455 p.4] |
| TX locked frequency | Ndiv x f_wanted | DS | [S0455 p.4] |
| IF (default) | 8.46 kHz (REG_3D = 0x2AAB), selectable 4.23-8.46 kHz or zero IF | DS | [S0466 p.14] |

## Matching and external components

| Item | 2018 | 2021 | Conf. | Sources |
|---|---|---|---|---|
| C1 (LNAIN DC-block) | 4.7 pF recommended | 100 pF recommended | DS / CONFLICT ([C009](../conflicts.md#c009)) | [S0455 p.4] [S0461 p.8] |
| L1 (input matching inductor) | recommended value "NC" | not stated | DS | [S0455 p.4] |
| C2 (PAOUT DC-block) | "DC-blocking" (value not stated) | same | DS | [S0455 p.4] [S0461 p.8] |
| DC level at pin 15 in RX | about 0 V | not stated | DS | [S0455 p.4] |
| Balun | not needed (single-ended LNA input and PA output) | same | DS | [S0455 p.4] [S0461 p.8] |
| TRM application schematic | part values present in the schematic text: 6.8 pF (C1, C3), 1 nF (C6), 1 uF (C5, C7, C8, C9, C13), 100 pF (C10, C12); which pin each connects to is not recoverable from the extracted text | | DS | [S0463 p.42] |

## Package and handling

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Package | QFN 4 x 4 mm, 32-pin, tape and reel, MOQ 3 k | DS | [S0455 p.1, p.13, p.19] |
| Tape pocket | A0 4.35 mm, B0 4.35 mm, K0 1.1 mm | DS | [S0455 p.15] |
| Reflow peak | 260 C, classification profile per figure; ramp-up <= 3 C/s; ramp-down <= 6 C/s | DS | [S0455 p.18] |
| Shelf life / floor life | 12 months sealed (< 40 C, 90 % RH); mount within 168 h at < 40 C / 60 % RH or store at 10 % RH | DS | [S0455 p.14] |
| ESD / RoHS | ESD sensitive; RoHS compliant | DS | [S0455 p.18] |

## Open questions

- Which of the two datasheet revisions applies to chips fitted in a given radio (see [conflicts.md](../conflicts.md): [C002](../conflicts.md#c002) RF coverage, [C006](../conflicts.md#c006) supply voltage, [C007](../conflicts.md#c007) TX power range).
- No thermal resistance, ESD ratings (HBM), or I/O drive strengths are given for the GPIO pins.

See also (source conflicts): [C008](../conflicts.md#c008) Power-down current.
