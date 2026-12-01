# BK4829: electrical characteristics

From the BK4829 datasheet DS-BK4829-E01 V1.0 (2023-05-26) [S0275]. Typical values at VDD = 3.3 V, 25 C unless stated. (DS)
BK4819 equivalents with both datasheet revisions: [bk4819/electrical.md](../bk4819/electrical.md). Power states and currents with
firmware context: [common/power-and-reset.md](../common/power-and-reset.md).

## Summary

- 3.0-3.6 V supply, -40 to +105 C operation (BK4819: -30 to +85 C), RX 49 mA, TX 43 mA, power-down 30 uA. [S0275 p.12] (DS)
- Coverage 18-580 MHz and 760-1160 MHz; TX power -5 to +8 dBm. [S0275 p.13-14] (DS)
- SPI timing is identical to BK4819. [S0275 p.14-15] [S0455 p.9] (DS)

## Absolute maximum ratings

| Parameter | Min | Typ | Max | Unit | Conf. | Sources |
|---|---|---|---|---|---|---|
| Supply voltage VDD | -0.3 | - | +3.6 | V | DS | [S0275 p.12] |
| I/O pin voltage VIO | -0.3 | - | VDD + 0.3 | V | DS | [S0275 p.12] |
| Storage temperature TSTR | -40 | 25 | 105 | C | DS | [S0275 p.12] |

## Recommended operating conditions

| Parameter | Min | Typ | Max | Unit | Conf. | Sources |
|---|---|---|---|---|---|---|
| Supply voltage VDD | 3.0 | - | 3.6 | V | DS | [S0275 p.12] |
| Operating temperature TOPR | -40 | 25 | 105 | C | DS | [S0275 p.12] |

Footnote: the temperature range depends mainly on the crystal, tolerance +/-2.5 ppm over the whole range. All min/max values are guaranteed across the recommended conditions. [S0275 p.12] (DS)

## Current consumption

| Parameter | Condition | Typ | Unit | Conf. | Sources |
|---|---|---|---|---|---|
| RX mode IRX | RX on | 49 | mA | DS | [S0275 p.12] |
| TX mode ITX | TX on | 43 | mA | DS | [S0275 p.12] |
| Power-down IPD | Sleep | 30 | uA | DS | [S0275 p.12] |

Firmware's sleep sequence reaches this state with REG_30 = 0 and REG_37 = 0x1D00; Ferrite quotes "about 30 uA (Beken's figure, against 49 mA receiving)". [S0084 drivers/bk4829/src/lib.rs#L376-L383] (SINGLE)

## Receiver characteristics

Conditions: a) 12 dB SINAD; b) first adjacent channel (+/-12.5 kHz); c) offset > 1 MHz; d) ETSI EN 300 296-1 V1.4.1; e) 1 kHz tone, 1.5 kHz deviation; f) -50 dBm input. [S0275 p.14] (DS)

| Parameter | Cond. | Min | Typ | Max | Unit | Sources |
|---|---|---|---|---|---|---|
| Operating frequency | - | 760 / 18 | - | 1160 / 580 | MHz | [S0275 p.13] |
| Sensitivity | a, d, e | -124 | -123 | - | dBm | [S0275 p.13] |
| Adjacent channel selectivity | b, d | 66 | 67 | 68 | dB | [S0275 p.13] |
| Blocking | c, d | 85 | 87 | 88 | dB | [S0275 p.13] |
| Intermodulation | d | 65.5 | 66 | 66 | dB | [S0275 p.13] |
| Earpiece output level | e | - | 146 | - | mVrms | [S0275 p.13] |
| SINAD (audio) | e, f | 53 | 53 | 53 | dB | [S0275 p.13] |
| Amplitude response | - | -3 | - | +3 | dB | [S0275 p.13] |
| Audio noise floor | - | - | 81 | - | dBm (as printed) | [S0275 p.13] |
| CTCSS sensitivity | - | - | -123 | - | dBm | [S0275 p.13] |
| CTCSS response time | - | 75 | - | 125 | ms | [S0275 p.13] |
| CTCSS frequency range | - | 62.5 | - | 250.3 | Hz | [S0275 p.13] |
| CDCSS sensitivity | - | - | -123 | - | dBm | [S0275 p.13] |
| CDCSS response time | - | - | 171 | - | ms | [S0275 p.13] |
| DCS code length | - | 23 | - | 24 | bit | [S0275 p.13] |
| DCS bit rate | - | - | 134.4 | - | Hz | [S0275 p.13] |
| SELCALL sensitivity | - | - | -123 | - | dBm | [S0275 p.13] |
| SELCALL response time | - | - | 30 | - | ms | [S0275 p.13] |
| SELCALL frequency range | - | 400 | - | 3000 | Hz | [S0275 p.13] |
| DTMF sensitivity | - | - | -123 | - | dBm | [S0275 p.13] |
| DTMF response time | - | - | 20 | - | ms | [S0275 p.14] |
| DTMF high band | - | 1209 | - | 1633 | Hz | [S0275 p.14] |
| DTMF low band | - | 697 | - | 941 | Hz | [S0275 p.14] |
| MIC input impedance | - | - | 25 | - | k ohm | [S0275 p.14] |

Measured (one unit, hobbyist): MDS -102 dBm at 1000 MHz, -77 dBm at 1160 MHz and at 1200 MHz, no reception at 1225 MHz. [S0430] (SINGLE; see [frequency-synthesis](../common/frequency-synthesis.md#band-ranges-and-conflicts))

## Transmitter characteristics

Conditions: a) depends on output matching and register settings; b) 1.5 kHz deviation; c) at sensitivity level. [S0275 p.14] (DS)

| Parameter | Cond. | Min | Typ | Max | Unit | Sources |
|---|---|---|---|---|---|---|
| Operating frequency | - | 760 / 18 | - | 1160 / 580 | MHz | [S0275 p.14] |
| Output power | a | -5 | - | 8 | dBm | [S0275 p.14] |
| ACPR 1st adjacent | - | - | 68 | 69 | dBc | [S0275 p.14] |
| ACPR alternate | - | - | 74 | 75 | dBc | [S0275 p.14] |
| Microphone sensitivity | b | - | 11 | - | mV | [S0275 p.14] |
| TX SINAD | c | - | 49 | - | dB | [S0275 p.14] |

## SPI timing

Identical to BK4819: fSCK 0-8 MHz, tHIGH/tLOW >= 25 ns, tS >= 20 ns, tHSDATA >= 10 ns, tHSCN >= 10 ns, tCDV 2-25 ns, tNXT >= 1 us, tR/tF <= 10 ns.
Table in [bk4819/electrical.md](../bk4819/electrical.md#spi-timing-3-wire-interface); BK4829 source [S0275 p.14-15] (DS). Protocol and field timing: [common/serial-bus.md](../common/serial-bus.md).

## Reference oscillator and synthesizer

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Crystal | 26 MHz default, parallel resonant, +/-2.5 ppm over temperature; also clocks the digital part | DS | [S0275 p.8-9, p.12] |
| Load capacitance | C_load = C1' C2' / (C1' + C2'); C1' = C1 + Cvar + Cpar; C2' = C2 + Cpar; Cpar about 1 pF | DS | [S0275 p.9-10] |
| Settling | < 0.3 ms on power-up or channel reselection | DS | [S0275 p.8] |
| Reference oscillator on K5v3/K1 and RT-950 boards | external 4-pin 26 MHz oscillator module (RT-950 Pro: with enable pin) | SINGLE | [S0523 p.1] [S0524 p.1] |

## Matching and application circuit

| Item | Value | Conf. | Sources |
|---|---|---|---|
| C1 (RX port DC-block) | 100 pF recommended | DS | [S0275 p.9] |
| C2 (TX port DC-block) | "DC-blocking" (no value) | DS | [S0275 p.9] |
| Balun | not needed | DS | [S0275 p.8] |
| Application schematic (Figure 5-1) | crystal on XO/XI; part values present: 6.8 pF (C1, C3), 1 nF (C6), 1 uF (C5, C7, C8, C9, C13), 100 pF (C10, C12); positions not recoverable from the text layer | DS | [S0275 p.18] |
| Power decoupling | "proper power supply decoupling must be used"; no values given | DS | [S0275 p.10] |

## Package and handling

| Item | Value | Conf. | Sources |
|---|---|---|---|
| Package | QFN32 4 x 4 mm; body D/E 3.90-4.10 mm (nom. 4.00), exposed pad D2/E2 2.80-3.00 mm (nom. 2.90), lead pitch e nom. 0.40 mm, lead width b 0.15-0.25 mm, thickness A 0.80-0.90 mm | DS | [S0275 p.19-20] |
| Ordering | BK4829QN32A, QFN32, -40 to +105 C, tape and reel, MOQ 3000 | DS | [S0275 p.26] |
| Reflow | peak 260 C; ramp-up <= 3 C/s; ramp-down <= 6 C/s; 25 C to peak <= 8 min | DS | [S0275 p.24-25] |
| Storage | 12 months in sealed bag (< 40 C, 90 % RH); mount within 168 h at < 40 C / 60 % RH or store at 10 % RH | DS | [S0275 p.20] |
| Compliance | RoHS; ESD sensitive | DS | [S0275 p.25] |

## Open questions

- No datasheet values for PA output at specific REG_36 settings on BK4829 (the TRM grid is BK4819 only).
- Thermal resistance, GPIO drive strengths, ESD ratings not given.

See also (source conflicts): [C002](../conflicts.md#c002) RF coverage (band ranges); [C006](../conflicts.md#c006) Supply voltage; [C008](../conflicts.md#c008) Power-down current; [C009](../conflicts.md#c009) LNA input DC-block capacitor C1 (4.7 pF vs 100 pF).
