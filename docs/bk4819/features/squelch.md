# Squelch (BK4819)

## Summary

The chip implements a hardware squelch with hysteresis. Three measurements (RSSI, "ex-noise" = out-of-band noise,
and the "glitch" count) are compared with an open and a close threshold each; which of the three take part is
selected by [REG_77](../registers/REG_77.md)`<15:8>`. The result is [REG_0C](../registers/REG_0C.md)`<1>`
(1 = link/open, 0 = loss/closed) and optionally an interrupt ([REG_3F](../registers/REG_3F.md)`<3:2>`). Delays
for opening and closing are programmed in [REG_4E](../registers/REG_4E.md). Thresholds are board/band
calibration data, not constants. The raw measurements are in [rssi-noise-glitch](rssi-noise-glitch.md).
BK4829 changes the REG_4E delay fields (see below and [diff-vs-bk4829](../../bk4829/diff-vs-bk4819.md)).

## Registers involved

| Register | Role |
|---|---|
| [REG_78](../registers/REG_78.md) | RSSI thresholds: `<15:8>` open (squelch = 1), `<7:0>` close (squelch = 0), 0.5 dB/step |
| [REG_4F](../registers/REG_4F.md) | ex-noise thresholds: `<14:8>` close, `<6:0>` open |
| [REG_4D](../registers/REG_4D.md) | `<7:0>` glitch threshold for squelch = 0 (close) |
| [REG_4E](../registers/REG_4E.md) | `<7:0>` glitch threshold for squelch = 1 (open); `<13:11>` open delay; `<10:9>` close delay |
| [REG_77](../registers/REG_77.md) | `<15:8>` squelch mode (which measurements) |
| [REG_0C](../registers/REG_0C.md) | `<1>` squelch result |
| [REG_02](../registers/REG_02.md) / [REG_3F](../registers/REG_3F.md) | squelch found/lost interrupt flag / enable |
| [REG_67](../registers/REG_67.md), [REG_65](../registers/REG_65.md), [REG_63](../registers/REG_63.md) | RSSI, ex-noise, glitch read-back |

## Fields

| Reg bits | Name | Values / reset | Conf. | Sources |
|---|---|---|---|---|
| REG_78<15:8> | RSSI threshold, squelch = 1 | reset 0x48 (72 = -124 dBm) | DS | [S0463 p.26], [S0466 p.23] |
| REG_78<7:0> | RSSI threshold, squelch = 0 | reset 0x46 (70 = -125 dBm) | DS | [S0463 p.26], [S0466 p.23] |
| REG_4F<14:8> | Ex-noise threshold, squelch = 0 | reset 0x2F (47) | DS | [S0463 p.26], [S0466 p.18] |
| REG_4F<6:0> | Ex-noise threshold, squelch = 1 | reset 0x2E (46) | DS | [S0463 p.26], [S0466 p.18] |
| REG_4D<7:0> | Glitch threshold, squelch = 0 | reset 0x20 (32); reset word 0xA020 | DS | [S0463 p.26], [S0466 p.18], [S0466 p.26] |
| REG_4E<7:0> | Glitch threshold, squelch = 1 | reset 0x08 | DS | [S0463 p.26], [S0466 p.18] |
| REG_4E<13:11> | Squelch = 1 delay | reset 5 ("5 ms") | DS | [S0463 p.26], [S0466 p.18] |
| REG_4E<10:9> | Squelch = 0 delay | vendor lists reset "0b111" for this 2-bit field; reset word 0x6F08 holds 11 here | DS, CONFLICT ([C026](../../conflicts.md#c026)) | [S0463 p.26], [S0466 p.26] |
| REG_77<15:8> | Squelch mode | 0x88 or 0xA8: RSSI + noise + glitch (reset 0xA8); 0xAA: RSSI + glitch; 0xCC: RSSI + noise; 0xFF: RSSI only | DS | [S0466 p.23] |
| REG_0C<1> | Squelch result | 1 = link, 0 = loss | DS | [S0463 p.26], [S0466 p.6] |

Reset words: REG_4D 0xA020, REG_4E 0x6F08, REG_4F 0x2F2E, REG_77 0xA8FF (vendor text says low byte 0xEF), REG_78 0x4846
[S0466 p.25-26]. DS (REG_77 low byte inconsistent inside the vendor document; K5 firmware and others write 0x88EF).
Bits 15:8 of REG_4D (0xA0), bit 14 and bit 8 of REG_4E are undocumented and are always written as in the reset words.

Threshold polarity (INFER from reset values, from egzumer's note "noise and glitch values are inverted compared to
rssi values", and from AFIK's validation rules): squelch opens when RSSI is above the RSSI open threshold and
ex-noise and glitch are below their open thresholds; it closes when RSSI falls below the RSSI close threshold or
noise/glitch rise above their close thresholds. So for RSSI open > close, for noise and glitch open < close.
[S0003 radio.c#L421-L451], [S0132 docs/bk4819.md#L100]. SINGLE.

BK4829 REG_4E: `<15:12>` squelch = 1 delay (reset 6), `<11:8>` squelch = 0 delay (reset 15), same reset word 0x6F08;
the BK4819 layout `<13:11>`/`<10:9>` must not be used on BK4829 [S0486 p.27], [S0083 manual/12-squelch.md#L69]. DS (BK4829).

Delay units are not documented beyond "default 5 ms"; hawk5 exposes open/close delay codes with default 1/1;
K5 default is open 5, close 3 [S0075 src/settings.c#L78-L79], [S0001 driver/bk4819.c#L332]. INFER: not milliseconds.

## Procedure: program squelch (K5 order)

1. `REG_70 = 0` (tones off).
2. `REG_4D = 0xA000 | close_glitch`.
3. `REG_4E = 0x6F00 | open_glitch` (open delay 5, close delay 3, bits 14 and 8 set).
4. `REG_4F = (close_noise << 8) | open_noise`.
5. `REG_78 = (open_rssi << 8) | close_rssi`.
6. `REG_47` route 0 (mute), then receive turn-on (see [sequences/rx](../sequences/rx.md)).

MULTI: identical order in DualTachyon, fagci, RT-890 stock-decompile and OpenRTX [S0001 driver/bk4819.c#L327-L337],
[S0081 driver/bk4819.c#L316-L331], [S0086 src/bk4819_ll.c#L369-L381], [S0546 platform/drivers/baseband/BK4819.c#L268-L281].
Variants: OneOfEleven writes `REG_4E = (1<<14)|(5<<11)|(3<<9)|open_glitch` (0x6E00|g, bit 8 cleared) [S0002 driver/bk4819.c#L597-L690];
egzumer `(1<<14)|(5<<11)|(6<<9)|g` (the OR makes close delay 2 and sets bit 11 anyway) [S0003 driver/bk4819.c#L696-L775];
hawk5 `(1<<14)|(delayOpen<<11)|(delayClose<<9)|go` [S0075 src/driver/bk4819.c#L522-L531]. OpenRTX init: `REG_4E = 0x6F15`,
`REG_4F = 0x3F3E` and later read-modify-write of thresholds preserving timing bits [S0546 platform/drivers/baseband/BK4819.c#L83-L85].

Squelch off (level 0): K5 writes open RSSI 0, open noise 127, open glitch 255, close RSSI 0, close noise 127,
close glitch 255 (always open) [S0001 radio.c#L381-L387]. MULTI with hawk5's `GetSql(0)` (RSSI 0, noise/glitch 255,
noise clamped to 127) [S0075 src/helper/measurements.c#L119-L123].

## How implementations compute thresholds

| Implementation | Method | Conf. | Sources |
|---|---|---|---|
| DualTachyon / egzumer (K5) | Calibration EEPROM. Base = 0x1E60 (RX band below 174 MHz) or 0x1E00 (otherwise) + squelch level (1..9). Six 16-byte tables at +0x00 open RSSI, +0x10 close RSSI, +0x20 open noise, +0x30 close noise, +0x40 close glitch, +0x50 open glitch. Noise values >= 0x80 are limited to 0x7F | SINGLE | [S0001 radio.c#L368-L402] |
| egzumer "more sensitive" (compile option) | open RSSI /2, open noise x2, open glitch x2; if close equals open, adjust close by 2 (RSSI -2, noise +2, glitch +2) | SINGLE | [S0003 radio.c#L421-L451] |
| hawk5 / s0v4 | `GetSql(level)` maps level 1..10 linearly: `ro` 60..180, `no` 64..12, `go` 100..0 (integer rounding of a linear map, C truncation); `rc = ro - 4`, `nc = no + 4`, `gc = go + 4`; level 0 returns RSSI 0 and noise/glitch 255 (always open). Table (level: ro, no, go): 1: 72, 60, 91; 2: 84, 55, 81; 3: 96, 49, 71; 4: 108, 44, 61; 5: 120, 39, 51; 6: 132, 34, 41; 7: 144, 29, 31; 8: 156, 23, 21; 9: 168, 18, 11; 10: 180, 13, 1 | SINGLE | [S0075 src/helper/measurements.c#L8-L13], [S0075 src/helper/measurements.c#L119-L134] |
| RT-890 OEFW | Per band calibration `R` (RSSI) and `N` (noise), plus tables by level 0..10. Glitch (table G = 0x20, 0x20, 0x1E, 0x1C ... 0x0E for levels 0..10): wide close = G, open = G - 1 (`REG_4D = G + 0xA000`, `REG_4E = G + 0x6EFF`); narrow close = G - 1, open = G - 2 (constants 0x9FFF and 0x6EFE). Noise: close = N + 12 + n[level], open = N - 6 + n[level] (wide) or N + 6 + n[level] (narrow), n = 0x0A, 0x0A, 9, ... 1. RSSI: open = R - 8 + r[level], close = R - 14 + r[level], r = 0, 0, 2, 4, 6, 10, 16, 22, 28, 34, 38. Defaults N = 40, R = 80 wide / 85 narrow | SINGLE | [S0225 driver/bk4819.c#L33-L68], [S0225 driver/bk4819.c#L302-L340], [S0225 radio/frequencies.c#L27-L30] |
| RT-890 omegatee | same shape; glitch `REG_4E = level + 0x4DFF` (high byte 0x4D); optional user base values | SINGLE | [S0268 driver/bk4819.c#L325-L476] |
| nicFW (RT-890) | init `REG_4D = 0xA029`, `REG_4E = 0x6F22`; squelch decision made in software (see below) | SINGLE | [S0235 nicfw/bk4819/bk4819.h#L39-L40] |
| AFIK (Rust) | level n: open RSSI = 44 + 16*n counts (8 dB/step: -130 dBm at level 1 up to -66 dBm), close = open - 2 (1 dB hysteresis); noise/glitch left one step below the permissive maximum | SINGLE | [S0132 crates/radio-bk4819/src/receive.rs#L316-L345] |
| Ferrite (K1, BK4829) | stock calibration: level n opens at table byte 0xF0C0[n], closes at 0xF0D0[n] (REG_78), each reduced by a per-band RSSI offset while the offset is below the open value; noise `REG_4F = n << 8 | (n - hysteresis)` by band class | SINGLE | [S0083 manual/12-squelch.md#L62-L64] |

(Computed during this review from the formula in `ConvertDomain`: hawk5 level 5 gives ro = 120 = -100 dBm, rc = 116, no = 39, nc = 43, go = 51, gc = 55.)

## Software squelch variants

- nicFW decides itself from `REG_65` (ex-noise) and `REG_67` (RSSI in half-dB relative to a per-band noise floor 62..110):
  hysteresis +/-2 half-dB on RSSI, +/-8 on noise, `targetdbm = (level-1)*12 (+2 closed / -2 open)`; noise above
  a high-noise level for more than 3 consecutive checks forces closed unless a sub-tone is detected [S0235 nicfw/bk4819/rssi.c#L10-L116],
  [S0235 nicfw/bk4819/rssi.c#L134-L150]. SINGLE.
- Ferrite (BK4829) offers both; default is the chip's decision (`REG_0C<1>`) with debounce: open after the bit read open
  for 30 ms and at least two reads, close after read closed for 100 ms and at least two reads [S0083 manual/12-squelch.md#L70-L77].
  Its software variant uses `REG_67` and `REG_65` with the chip thresholds [S0083 manual/12-squelch.md#L70]. SINGLE.

## Reading the result

- Poll `REG_0C<1>`: 1 = signal (link). hawk5, RT-890 OEFW and OpenRTX all read it this way [S0075 src/driver/bk4819.c#L541-L545],
  [S0225 driver/bk4819.c#L498-L505]. MULTI.
- Interrupt: enable `REG_3F<3>` (found) and `REG_3F<2>` (lost); flags in `REG_02<3>` and `REG_02<2>`; clear by writing
  `REG_02 = 0` [S0463 p.30-32]. DS. NOTE: DualTachyon's app treats `REG_02<2>` ("Squelch Lost") as "signal present /
  receive" and `REG_02<3>` ("Squelch Found") as "signal gone" (it lights the RX LED on `<2>`), which is the opposite of
  the literal reading; use `REG_0C<1>` for the state and verify on hardware [S0001 app/app.c#L563-L570]. SINGLE, see conflicts.

## Open delay while scanning

During scan steps a short open delay lets the squelch report within the step; stock K1 uses 7 (the longest) for normal
receive and 0 for scan steps, writing only `REG_4E<15:12>` on BK4829 [S0083 manual/12-squelch.md#L68-L69]. SINGLE (BK4829).

## Timing

Open delay/close delay as programmed; RSSI and noise measurement windows: glitch counts "within about 10 ms"
(BK4829 doc) [S0486 p.33]. DS. After tuning, a settle time is needed before the squelch result is meaningful
([spectrum-scan](spectrum-scan.md)).

## Variants between implementations

See tables. Warning from OneOfEleven: writing the `REG_77` mode values from reset experiments "messes up the
squelch" (comment, K5) while hawk5 uses 0x88/0xAA/0xCC/0xFF in `REG_77<15:8>` [S0002 driver/bk4819.c#L597-L606],
[S0075 src/driver/bk4819.c#L32], [S0075 src/driver/bk4819.c#L537-L539]. CONFLICT ([C054](../../conflicts.md#c054)) (unresolved).

## Open questions

- Unit of the open/close delay fields.
- Exact meaning of "Squelch Found/Lost" interrupt polarity.
- Role of REG_77 low byte (0xEF vs 0xFF).

See also (source conflicts): [C014](../../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost); [C027](../../conflicts.md#c027) REG_4D / REG_4E glitch thresholds reversed in the vendor demo; [C045](../../conflicts.md#c045) Squelch state source on K1 (REG_0C<1> vs events).
