# Receive and transmit filter bandwidth (REG_43) (BK4819)

## Summary

[REG_43](../registers/REG_43.md) packs the RF (IF channel) filter bandwidth, a narrower "weak signal" bandwidth,
the TX audio low-pass filter, a bandwidth mode, and a +6 dB post-demodulator gain. All wide/narrow/narrower
presets in firmware are different whole-word writes to this one register. Reset value 0x4048
[S0466 p.25]. DS. The same register also scales the IF selected by [REG_3D](../registers/REG_3D.md)
(see [modulation](modulation.md)). Channel spacing 6.25/12.5/20/25 kHz is selected here [S0463 p.39]. DS.
BK4829 differs (table below, details in [diff-vs-bk4819](../../bk4829/diff-vs-bk4819.md)).

## Registers involved

[REG_43](../registers/REG_43.md), [REG_3D](../registers/REG_3D.md), [REG_3C](../registers/REG_3C.md),
[REG_2B](../registers/REG_2B.md) (AF filter disables), [REG_7E](../registers/REG_7E.md) (DC filters).

## REG_43 fields (BK4819)

| Bits | Name | Values | Conf. | Sources |
|---|---|---|---|---|
| 14:12 | RF filter bandwidth (Apass 0.1 dB) | 0 1.7 kHz, 1 2.0, 2 2.5, 3 3.0, 4 3.75, 5 4.0, 6 4.25, 7 4.5; doubled if bit 5 = 1 | DS | [S0463 p.39], [S0466 p.16] |
| 11:9 | RF filter bandwidth when signal is weak | same table as 14:12; doubled if bit 5 = 1 | DS | [S0463 p.39], [S0466 p.16-17] |
| 8:6 | AF TX LPF2 (Apass 1 dB) | 0 3 kHz (25 kHz spacing), 1 2.5 kHz (12.5 kHz spacing), 2 2.75, 3 3.5, 4 4.5, 5 4.25, 6 4.0, 7 3.75 | DS | [S0463 p.39], [S0466 p.17] |
| 5:4 | Bandwidth mode | 00 12.5k, 01 6.25k, 10 25k/20k; 11 undocumented (used by some forks as "wider") | DS | [S0463 p.40], [S0466 p.17], [S0268 driver/bk4819.c#L510] |
| 3 | undocumented | 1 in every known firmware word | MULTI | [S0546 platform/drivers/baseband/radio_C62.cpp#L64-L80], [S0003 driver/bk4819.c#L616-L640] |
| 2 | Gain after FM demodulation | 1 = +6 dB, 0 = 0 dB | DS | [S0466 p.17] |
| 1:0, 15 | undocumented | 0 in normal firmware words | SINGLE | [S0546 platform/drivers/baseband/radio_C62.cpp#L88-L102] |

Bit 5 is the "x2" selector: it is set exactly when BW mode is 10 (25k/20k) or 11. DS (S0466 p.16),
INFER for the equivalence with the BW-mode field.

BK4829 REG_43<14:12> and <11:9> use a different table: 0 2 kHz, 1 2.5, 2 3, 3 3.5, 4 4, 5 4.5, 6 5.0, 7 5.5;
<8:6> TX LPF2: 4 5.5 kHz, 5 5.0, 6 4.5, 7 4, 0 3, 1 2.5, 2 2.75, 3 3.5 [S0486 p.24-25]. DS.
Reset default is also 0x4048 [S0486 p.38]. DS. Note the same 3-bit codes map to different bandwidths
than BK4819 above 2 kHz; do not share tables between chips.

## Presets written by implementations

Decoding uses the BK4819 table above. "x2" applied when BW mode is 10.

| Implementation / preset | REG_43 | RF BW | weak BW | TX LPF2 | BW mode | Conf. | Sources |
|---|---|---|---|---|---|---|---|
| DualTachyon K5 wide | 0x3028 | 3 (6 kHz after x2) | 0 (3.4 kHz) | 0 (3 kHz) | 25k | SINGLE | [S0001 driver/bk4819.c#L292-L298] |
| DualTachyon K5 narrow | 0x4048 | 4 (3.75 kHz) | 0 (1.7 kHz) | 1 (2.5 kHz) | 12.5k | MULTI | [S0001 driver/bk4819.c#L297], [S0225 driver/bk4819.c#L343-L350], [S0235 nicfw/bk4819/bk4819.c#L173-L176] |
| RT-890 wide | 0x3028 | same as K5 wide | | | 25k | MULTI | [S0225 driver/bk4819.c#L343-L350], [S0235 nicfw/bk4819/bk4819.c#L173-L176] |
| OneOfEleven wide | 0x4528 | 4 (x2 = 7.5) | 2 (x2 = 5) | 4 (4.5 kHz) | 25k | SINGLE | [S0002 driver/bk4819.c#L457-L553] |
| OneOfEleven narrow | 0x4588 | 4 (3.75) | 2 (2.5) | 6 (4.0 kHz) | 12.5k | SINGLE | [S0002 driver/bk4819.c#L457-L553] |
| OneOfEleven narrower | 0x3458 | 3 (3.0) | 2 (2.5) | 1 (2.5 kHz) | 6.25k | SINGLE | [S0002 driver/bk4819.c#L457-L553] |
| egzumer wide | 0x45A8 (weak differs) or 0x49A8 (weak same, `weak_no_different`) | 4 | 2 or 4 | 6 (4.0 kHz) | 25k | SINGLE | [S0003 driver/bk4819.c#L561-L663] |
| egzumer narrow | 0x4408 or 0x4808 | 4 | 2 or 4 | 0 (3 kHz) | 12.5k | SINGLE | [S0003 driver/bk4819.c#L561-L663] |
| egzumer narrower | 0x3658 in both cases (the code ORs `0u<<9` over a preset that already holds 3, so the "weak differs" variant does not narrow) | 3 | 3 | 1 | 6.25k | SINGLE | [S0003 driver/bk4819.c#L561-L663] |
| nicFW AM | 0x0028 | 0 (3.4 kHz after x2) | 0 | 0 | 25k | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L173-L176] |
| hawk5 AM (comment only) | 0x347C | 3 | 2 | 1 | 11 | SINGLE | [S0075 src/driver/bk4819.c#L398] |
| ARDF near-deaf steps | 0x0058 (1.7 kHz RF both, 6.25k) / 0x0018 (BW mode 01, TX LPF2 0) | 0 | 0 | 1 / 0 | 6.25k | SINGLE | [S0109 firmware-v1/app/ardf.c#L117-L121] |
| OpenRTX C62 M17 RX | 0x7808 (12.5k) / 0x7828 (25k) / 0x7E28 (widest documented) | 7 | 4 / 4 / 7 | 0 | 12.5k / 25k | SINGLE | [S0546 platform/drivers/baseband/radio_C62.cpp#L64-L80] |
| omegatee (RT-890 APRS fork) 6.25 / 12.5 / 25 / "wide-wide" | 0x0058 / 0x4848 / 0x3628 / 0x7E38 | 0 / 4 / 3 / 7 | same as RF | 1 / 1 / 0 / 0 | 01 / 00 / 10 / 11 | SINGLE | [S0268 driver/bk4819.c#L478-L515] |

Weak-signal bandwidth semantics: when the weak-signal field is narrower than the main field the chip narrows
the channel filter at low SNR. egzumer exposes a flag to make them equal; OpenRTX does the same for M17
("leaving it narrower makes the chip narrow the channel filter at low SNR") [S0003 driver/bk4819.c#L561-L663],
[S0546 platform/drivers/baseband/radio_C62.cpp#L64-L80]. SINGLE.

### hawk5 / s0v4 ten-step bandwidth ladder

Both drivers expose BW index 0..9 (6k, 7k, 9k, 10k, 12k, 14k, 17k, 20k, 23k, 26k) and build REG_43 from
per-step arrays indexed by `9 - index`: `rf`, `weak`, `af`, `bs` = BW mode. Final word is
`(rf<<12)|(weak<<9)|(af<<6)|(bs<<4)|(1<<3)` with bit 2 and bits 1:0 zero [S0248 src/driver/bk4819.c#L312-L384],
[S0075 src/driver/bk4819.c#L378-L400]. SINGLE lineage (hawk5 sets weak = rf; s0v4 and reborn use a separate
`weak` array).

| UI step | rf | s0v4 weak | af | bs | hawk5 REG_43 | s0v4 REG_43 |
|---|---|---|---|---|---|---|
| 6k | 0 | 0 | 1 | 1 | 0x0058 | 0x0058 |
| 7k | 1 | 0 | 2 | 1 | 0x1298 | 0x1098 |
| 9k | 1 | 1 | 0 | 0 | 0x1208 | 0x1208 |
| 10k | 3 | 2 | 3 | 0 | 0x36C8 | 0x34C8 |
| 12k | 1 | 1 | 0 | 2 | 0x1228 | 0x1228 |
| 14k | 2 | 2 | 0 | 2 | 0x2428 | 0x2428 |
| 17k | 3 | 2 | 7 | 2 | 0x37E8 | 0x35E8 |
| 20k | 4 | 3 | 6 | 2 | 0x49A8 | 0x47A8 |
| 23k | 5 | 4 | 5 | 2 | 0x5B68 | 0x5968 |
| 26k | 7 | 6 | 4 | 2 | 0x7F28 | 0x7D28 |

(Words computed from the arrays with the formula above; the arrays are `rf = 7,5,4,3,2,1,3,1,1,0`,
`af = 4,5,6,7,0,0,3,0,2,1`, `bs = 2,2,2,2,2,2,0,0,1,1`, `weak = 6,4,3,2,2,1,2,1,0,0` in `9 - index` order.)

### Spectrum analyzer scan words

egzumer/fagci spectrum uses one REG_43 word per scan step and swaps it for a "listen" word when audio is opened
[S0003 app/spectrum.h#L52-L85]. SINGLE.

| Scan step | REG_43 |
|---|---|
| 0.01, 0.1, 0.5, 1, 2.5 kHz | 0x0058 |
| 5 kHz | 0x2458 |
| 6.25 kHz | 0x4858 |
| 8.33 and 10 kHz | 0x6C48 |
| 12.5 kHz | 0x7F08 |
| 25 kHz and 100 kHz | 0x3628 |
| listen 25k / 12.5k / 6.25k | 0x3628 / 0x7F08 / 0x4858 |

## 25 kHz channels and TETRA

The BK4819 can demodulate 25 kHz-wide channels by "setting a single register" (REG_43) [S0349], used for
TETRA RX on the Retevis C62 with REG_43 = 0x7E28, "widest documented setting" [S0546 platform/drivers/baseband/radio_C62.cpp#L64-L80].
SINGLE. The response is not flat across the passband [S0349].

## IF frequency

IF = value from the REG_3D table, doubled when REG_43<5> = 1 [S0466 p.14]. DS. See
[modulation](modulation.md) for the table.

## Procedure: set bandwidth

1. Write the whole REG_43 word for the chosen preset (single write; no other register must change). All
   reviewed firmware does this in one write [S0001 driver/bk4819.c#L292-L298]. SINGLE
2. TX uses the same register; K5 firmware rewrites REG_43 with the TX channel's bandwidth before
   `PrepareTransmit` (step order in [sequences/tx](../sequences/tx.md)) [S0001 radio.c#L658-L673]. SINGLE

## Timing

No settle time documented for REG_43. Spectrum code writes REG_43 immediately before reading RSSI without a
delay [S0003 app/spectrum.c#L1190-L1196]. SINGLE.

## Variants between implementations

See preset table. BK4829 K1 driver ignores the weak flag and uses 0x3028 wide, 0x4048 narrow, 0x2058
narrower, 0x345C "stock AM preset" [S0005 App/driver/bk4829.c#L687-L726]; transcribed here only as a pointer,
details belong to the BK4829 pages. SINGLE

## Open questions

- What are BW mode 11, bits 15, 1:0 and bit 3?
- Are the RF bandwidth codes half-bandwidths? The widest value 4.5 kHz x2 = 9 kHz for a 25 kHz channel suggests so
  (INFER; vendor text says only "RF filter bandwidth").
- Why do the TX LPF2 code choices differ between 1o11 (4.5/4.0 kHz) and stock (3.0/2.5 kHz)?

See also (source conflicts): [C023](../../conflicts.md#c023) TX low-pass LPF2 (REG_43<8:6>) selection.
