# Receive AGC and gain tables (BK4819)

## Summary

The receive chain has four gain stages that the chip switches as a unit through a five-entry gain table:
LNA-short, LNA, mixer, PGA. [REG_7E](../registers/REG_7E.md)`<15>` selects automatic gain control (0) or a fixed
table index (1); `REG_7E<14:12>` is the fixed index. In auto mode the chip compares an internal signal-strength
reading with the thresholds in [REG_49](../registers/REG_49.md) and steps the table index down or up
[S0466 p.6-7], [S0466 p.18], [S0466 p.23-24]. DS for the registers; the stepping mechanism is a description
by egzumer of observed behaviour [S0359]. SINGLE.

Practical firmware either leaves the hardware AGC alone (FM), pins the index and rewrites a table entry from
software (AM), or fixes the index to pick an attenuation (manual RF gain, ARDF, spectrum).
BK4829 differs in defaults and bit layouts of neighbouring registers; see [diff-vs-bk4819](../../bk4829/diff-vs-bk4819.md).

## Registers involved

| Register | Role |
|---|---|
| [REG_7E](../registers/REG_7E.md) | `<15>` AGC fix (1) / auto (0); `<14:12>` fix index; `<5:3>` TX DC filter BW; `<2:0>` RX DC filter BW; reset 0x302E |
| [REG_10](../registers/REG_10.md) to [REG_14](../registers/REG_14.md) | Gain tables for index 0, 1, 2, 3 and -1 |
| [REG_49](../registers/REG_49.md) | AGC thresholds and Lo selection |
| [REG_7B](../registers/REG_7B.md), [REG_7C](../registers/REG_7C.md) | "RSSI table" (RSSI correction per gain index, INFER) |
| [REG_62](../registers/REG_62.md) | read-back of AGC / LNA-peak RSSI (hawk5, S0002 TBR) |
| [REG_13](../registers/REG_13.md) | table entry for index 3 (max gain slot), the one rewritten by software gain control |

## Fields

### REG_7E

| Bits | Name | Values | Conf. | Sources |
|---|---|---|---|---|
| 15 | AGC fix mode | 1 fixed, 0 auto | DS | [S0466 p.23] |
| 14:12 | AGC fix index | 011 = 3 (max gain), 010 = 2, 001 = 1, 000 = 0, 111 = -1, 110 = -2, 101 = -3, 100 = -4 (min) | DS | [S0466 p.23-24], [S0486 p.37] |
| 11:5 or 11:6 | signal strength seen by AGC (read-back, not in vendor docs) | 7 bits per egzumer struct, 6 bits per hawk5 and egz wiki | CONFLICT ([C037](../../conflicts.md#c037)) | [S0003 driver/bk4819.c#L331-L352], [S0075 src/driver/bk4819.c#L1085-L1087], [S0359] |
| 5:3 | DC filter BW for TX (MIC in); 000 bypass; reset 101 | | DS | [S0466 p.24] |
| 2:0 | DC filter BW for RX (IF in); 000 bypass; reset 110 | | DS | [S0466 p.24] |

Index encoding in software: 0..3 are written as is, -1..-4 as 7..4. krisfail's driver clamps the argument to
-4..3 and writes `(1<<15) | (encoded << 12)` after clearing both fields [S0545 driver/bk4819.c#L270-L289].
SINGLE.

Index to table mapping: 3 -> REG_13, 2 -> REG_12, 1 -> REG_11, 0 -> REG_10, -1 -> REG_14 [S0466 p.6-7]. DS.
Indices -2..-4 are not documented; egzumer's gain read-back maps every negative index to REG_14 and AGC has been
seen at -2 [S0003 driver/bk4819.c#L346-L352], [S0359]. SINGLE, INFER.

### Gain table entry (REG_10..REG_14, identical layout)

| Bits | Stage | Code to attenuation (vendor values) | Conf. | Sources |
|---|---|---|---|---|
| 9:8 | LNA gain short | 11 = 0 dB, 10 = -11, 01 = -16, 00 = -19 | DS (but see conflict) | [S0466 p.6] |
| 7:5 | LNA gain | 111 = 0, 110 = -2, 101 = -4, 100 = -6, 011 = -9, 010 = -14, 001 = -19, 000 = -24 | DS | [S0466 p.6] |
| 4:3 | Mixer gain | 11 = 0, 10 = -3, 01 = -6, 00 = -8 | DS | [S0466 p.7] |
| 2:0 | PGA gain | 111 = 0, 110 = -3, 101 = -6, 100 = -9, 011 = -15, 010 = -21, 001 = -27, 000 = -33 | DS | [S0466 p.7] |

Total attenuation of a word is the sum of the four stage values. 10-bit field, bits 15:10 unused/zero.
Tables run from max (index 3) to min (index -1).

Reset values: REG_10 0x0038, REG_11 0x025A, REG_12 0x037B, REG_13 0x03DE, REG_14 0x0000
[S0466 p.7], [S0466 p.25]. DS.

### REG_49 (AGC thresholds)

| Bits | Name | Values | Conf. | Sources |
|---|---|---|---|---|
| 15:14 | High/Low Lo selection | 0x auto, 10 = Low Lo, 11 = High Lo | DS | [S0466 p.18] |
| 13:7 | RF AGC high threshold | 1 dB/LSB, reset 0x50 | DS | [S0466 p.18] |
| 6:0 | RF AGC low threshold | 1 dB/LSB, reset 0x30 | DS | [S0466 p.18] |

Reset value 0x2830 (high 80, low 48) [S0466 p.25]. DS.

### REG_7B / REG_7C

Vendor lists both as "RSSI table" with reset 0xAE34 and 0x8000 [S0466 p.23], [S0466 p.26]. DS. egzumer's analysis:
they are probably RSSI correction values for gain indexes 2 to -1, applied when the index changes, so the
RSSI reading is continuous across gain switches [S0359]. SINGLE, INFER.

## Values written by implementations

### Stock-derived K5 profile ("DisableAGC / SetAGC(0)")

`REG_13 = 0x03BE`, `REG_12 = 0x037B`, `REG_11 = 0x027B`, `REG_10 = 0x007A`, `REG_14 = 0x0019`,
`REG_49 = 0x2A38` (high 84, low 56), `REG_7B = 0x8420`. Written in this order at init by DualTachyon and
OneOfEleven; same constants in the RT-890 stock-derived driver and OpenRTX C62
[S0001 driver/bk4819.c#L171-L179], [S0002 driver/bk4819.c#L283-L353], [S0225 driver/bk4819.c#L144-L152],
[S0546 platform/drivers/baseband/BK4819.c#L59-L66]. MULTI (K5 lineage + RT-890 OEFW + OpenRTX).

Decoded with vendor values (negative dB of maximum gain): REG_13 -7 dB, REG_12 -24, REG_11 -35, REG_10 -49, REG_14 -70.
Alternate profile `SetAGC(1)` in DualTachyon: REG_12 0x037C, REG_14 0x0018, REG_7B 0x318C, REG_7C 0x595E,
REG_20 0x8DEF and an eight-step REG_06 loop [S0001 driver/bk4819.c#L180-L198]. SINGLE, dead path
(DualTachyon only calls profile 0).

AM variant (no AM fix): `REG_14 = 0x0000` and `REG_49 = (50<<7)|32 = 0x1920`
[S0003 driver/bk4819.c#L317]. Robzyl uses `REG_49 = (50<<7)|20 = 0x1914` for AM and `(84<<7)|66 = 0x2A42` for FM/USB
[S0100 driver/bk4819.c#L265-L292]. omegatee uses vendor default tables for FM and an "optimised" set for AM/SSB:
REG_13 0x03FF, REG_12 0x039C, REG_11 0x0273, REG_10 0x0231, REG_14 0x0000, `REG_49 = (44<<7)|20`
[S0268 driver/bk4819.c#L582-L650]. SINGLE each.

Hawk5 re-writes tables 12/11/10/14 as 0x037C, 0x027B, 0x007A, 0x0019 and REG_13 either 0x03BE (auto) or a
manual-gain entry; `REG_49 = 0x2A38`, `REG_7B = 0x8420` [S0075 src/driver/bk4819.c#L276-L345]. SINGLE.

nicFW writes `REG_49 = 0x2A38`, `REG_7B = 0x8420` at init and, per channel, `REG_14 = 0x0019` plus all four
tables from its 43-entry gain list [S0235 nicfw/bk4819/bk4819.h#L10-L25], [S0235 nicfw/bk4819/bk4819.c#L158-L172]. SINGLE.

BK4829 stock-aligned values (0x0318, 0x033A, 0x03DB, 0x03DF, 0x0210, REG_49 0x2AB2, REG_7B 0x73DC): see the
BK4829 pages [S0005 App/driver/bk4829.c#L114-L121]. SINGLE

## Hardware auto, fixed and software modes

| Mode | Registers | Conf. | Sources |
|---|---|---|---|
| Hardware auto | `REG_7E<15>=0`, `<14:12>` left at 3 | MULTI | [S0003 driver/bk4819.c#L243-L268], [S0075 src/driver/bk4819.c#L317-L345] |
| Fixed index | `REG_7E<15>=1` and `<14:12>=idx` (clear both fields first) | MULTI | [S0545 driver/bk4819.c#L270-L289], [S0268 driver/bk4819.c#L651-L670] |
| Fixed min as experiment | `REG_7E<15>=1`, idx = 0b100 | SINGLE | [S0100 driver/bk4819.c#L214-L224] |
| Manual RF gain via REG_13 | Auto/fixed with idx 3 and REG_13 holding the wanted table word | SINGLE | [S0075 src/driver/bk4819.c#L317-L345], [S0003 am_fix.c#L364] |
| Spectrum analyzer | save REG_30/37/3D/43/47/48/7E, set modulation, optional AGC lock (REG_13 menu), restore on exit | SINGLE | [S0003 app/spectrum.c#L224-L246] |

A `REG_7E` write with other bits preserved is required: 0x302E is the reset word and every K5 driver preserves
bits 5:0 and 11:6 [S0003 driver/bk4819.c#L243-L255]. SINGLE.

## AM fix (software AGC for AM)

Problem: the hardware AGC leaves the AM demodulator saturating on strong signals, and the hardware AGC can
drop the index to -1 before the software can react (egzumer therefore locks the AGC in AM)
[S0003 am_fix.c#L18-L25], [S0359]. SINGLE lineage (OneOfEleven, adopted by egzumer, F4HWN, fagci, vuurwerk).

Procedure (egzumer `AM_fix_10ms`, called every 10 ms while receiving AM) [S0003 am_fix.c#L261-L376]: SINGLE

1. With the AGC fixed at index 3 (`REG_7E<15>=1`, idx 3), the software owns `REG_13`.
2. Read RSSI (`REG_67<8:0>`); average with the previous sample when the previous was > 0.
3. `diff_dB = (rssi - desired) / 2` with `desired = (-89 + 160) * 2 = 142` (raw RSSI counts, -89 dBm).
4. If `diff_dB > 0` (too strong): if `diff_dB >= 10`, search the table downwards for the first entry whose dB
   value is `<= current_dB - diff_dB + 8`; otherwise step down one index. Table index never below 1.
   If the index changed, set the hold counter to 30 (300 ms).
5. If `diff_dB >= -6`, set the hold counter to 30 (6 dB hysteresis, prevents hunting).
6. Each tick decrement the hold counter; when it is 0 step the index up by one (limit: table size - 1).
7. Write `REG_13 = table[index].reg`. The applied gain reduction `table[0].dB - table[index].dB` is added back to
   RSSI readings for display (+ `2 *` in raw units for spectrum) [S0003 am_fix.c#L363]. SINGLE
8. On a frequency change the RSSI average and the hold counter are cleared; the table index itself is only reset to 0 (original word 0x03BE) at boot [S0003 am_fix.c#L230-L252]. (vuurwerk resets it on every frequency change.) SINGLE

Table (REG_13 word, dB label in egzumer's scale; entry 0 is the stock word) [S0003 am_fix.c#L100-L146]. SINGLE:

```
 0 0x03BE  -7   1 0x0000 -93   2 0x0008 -91   3 0x0010 -88   4 0x0001 -87
 5 0x0009 -85   6 0x0011 -82   7 0x0002 -81   8 0x000A -79   9 0x0012 -76
10 0x0003 -75  11 0x000B -73  12 0x0013 -70  13 0x0004 -69  14 0x000C -67
15 0x000D -64  16 0x001C -61  17 0x001D -58  18 0x001E -55  19 0x001F -52
20 0x003E -50  21 0x003F -47  22 0x005E -45  23 0x005F -42  24 0x007E -40
25 0x007F -37  26 0x009F -34  27 0x00BF -32  28 0x00DF -30  29 0x00FF -28
30 0x01DF -26  31 0x01FF -24  32 0x02BF -23  33 0x02DF -21  34 0x02FF -19
35 0x035E -17  36 0x035F -14  37 0x037E -12  38 0x037F  -9  39 0x038F  -6
40 0x03BF  -4  41 0x03DF  -2  42 0x03FF   0
```

Anomaly: entry 39 is annotated "3 4 3 7" (mixer 0 dB) but the word 0x038F has mixer code 1 (-6 dB), i.e. it is
12 dB down in egzumer's scale and 12 dB down in vendor's, not 6; the intended word is probably 0x039F. The
identical value is in nicFW's list [S0235 nicfw/core/codedata.h#L129-L172]. INFER; see conflicts.

nicFW variant `bkAmFix`: `amf = amFix > 6 ? amFix*2 : 12`; each call reads RSSI, decrements the gain index
when `rssi > amf + 10`, increments when `rssi < amf - 10`, clamped to 1..42, and applies
`bkSetGain(index)` [S0235 nicfw/bk4819/bk4819.c#L466-L480]. SINGLE.

Vuurwerk's `gain_staging` applies the same idea to FM: target -75 dBm, hold 150 ms (fast signals), 500 ms (slow
carriers) or 300 ms default, 100 ms heartbeat that re-asserts REG_13 [S0201 gain_staging.c#L38], [S0201 gain_staging.c#L52-L160].
SINGLE.

krisfail's FM guard: RSSI >= -58 dBm fixes the index at -4, RSSI <= -78 returns to hardware auto, a sudden change
(RSSI delta >= 12 dB or gain delta >= 8) fixes index -3 and holds for 200 ms [S0545 app/rx_feature_state.c#L455-L471].
SINGLE.

## Manual gain tables (index to attenuation)

hawk5 exposes 31 manual gain steps; each step writes `REG_13` with the word below while the AGC index is
fixed at 3, and shows the attenuation in dB [S0075 src/driver/bk4819.c#L37-L72]. SINGLE. All 31 attenuations equal the
vendor-scale sum of the stage codes (verified by decoding every word):

```
0x3FF 0   0x3F7 3   0x3EF 6   0x3E7 8   0x3E6 11  0x3E5 14  0x3E4 17  0x3D3 20
0x3B3 22  0x3C3 25  0x3B2 28  0x3C2 31  0x3B1 34  0x3F0 36  0x3E8 39  0x390 42
0x3A0 45  0x368 48  0x360 50  0x348 53  0x2A0 56  0x301 59  0x20A 62  0x248 64
0x10A 67  0x201 70  0x109 73  0x200 76  0x001 78  0x100 81  0x000 84
```

The ARDF fork carries 17 steps "measured on a UV-K5+" (REG_13 word : dB relative to 0x03FF): 0x0000:-79, 0x0109:-74,
0x0148:-69, 0x012A:-64, 0x0104:-59, 0x000E:-54, 0x020D:-49, 0x020F:-44, 0x0057:-39, 0x008D:-34, 0x00C6:-29, 0x02FB:-24,
0x03EB:-19, 0x03D4:-14, 0x03FC:-9, 0x03FE:-4, 0x03FF:0 [S0109 firmware-v1/app/ardf.c#L68-L85]. SINGLE.
Total absolute deviation of these 17 measurements from the vendor-scale sum is 31 dB, from egzumer's scale 102 dB
(computed during this review).

## Gain scale conflict

Vendor documents LNA-short as 0, -11, -16, -19 dB (codes 3, 2, 1, 0). egzumer's table uses 0, -19, -24, -28 dB
("corrected'ish", "read from spectrum") [S0003 am_fix.c#L81-L92], [S0003 driver/bk4819.c#L270-L305]. The hawk5
manual gain table and the ARDF measurements match the vendor scale. See conflicts. Use the vendor scale in
drivers unless calibrated otherwise (INFER; recommendation only).

## Procedure: choose RF gain

1. For automatic gain: write `REG_7E` with bit 15 = 0 (preserve other bits), program the five table registers
   and `REG_49` once, `REG_7B = 0x8420`.
2. For a fixed attenuation: write `REG_13` (or the table entry for the fixed index), set `REG_7E<15>=1` and
   `<14:12>=3` (the index that selects REG_13).
3. For AM with software control: lock the AGC (as step 2) and run the loop above every 10 ms.

## Timing

AM fix: 10 ms tick, 300 ms hold [S0003 am_fix.c#L344-L349]. SINGLE. Hardware AGC settle time is undocumented.

## Variants between implementations

See above. BK4829 initial tables differ entirely (see leads/BK4829 pages).

## Open questions

- Which stage-attenuation scale is correct for LNA-short? (see conflict)
- What do indices -2..-4 select?
- Exact function and units of REG_7B/REG_7C, REG_06, REG_20 and whether REG_7E signal-strength field is 6 or 7 bits.
- Does the hardware AGC use `REG_49<15:14>` (Lo selection) at all? All implementations write 0.

See also (source conflicts): [C018](../../conflicts.md#c018) LNA short gain steps (REG_10..REG_14 bits 9:8); [C020](../../conflicts.md#c020) AGC "mode 1" register table; [C043](../../conflicts.md#c043) AM-fix gain table entry 39.
