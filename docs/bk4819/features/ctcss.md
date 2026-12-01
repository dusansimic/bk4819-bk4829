# CTCSS (continuous sub-audible tone): TX, RX, tail elimination, scan readback

## Summary

The BK4819 generates and detects CTCSS in hardware. One register, REG_07, is a multi-slot
register: bits 15:13 select which detector/generator slot the 13-bit word in bits 12:0 is written
to (CTC1 = the main tone, CTC2 = the short 55 Hz tail detector). REG_51 selects CTCSS vs CDCSS
mode, enables transmission and sets the tone level. REG_52 holds detection thresholds and the
tail-generation switch. Detection results come back in REG_0C (status) and REG_02 (interrupt
flags); an independent "scan" detector reports the tone frequency in REG_68. [S0463 p.12-14] DS

Crystal assumption: all words below are for the 13/26 MHz crystal family (the chip default is
26 MHz). For 12.8/19.2/25.6/38.4 MHz crystals the vendor gives a second constant set (see
Formulas). [S0463 p.13] DS

Sibling pages: [cdcss.md](cdcss.md) (digital codes, 134.4 Hz tail), [interrupts-and-gpio.md](interrupts-and-gpio.md),
sequences: [../sequences/ctcss.md](../sequences/ctcss.md).

## Registers involved

| Register | Role here |
|---|---|
| [REG_07](../registers/REG_07.md) | Tone word slots: CTC1 (TX tone and RX detect), CTC2 (55 Hz tail detect), CDCSS baud word |
| [REG_51](../registers/REG_51.md) | TX enable, CTCSS/CDCSS select, 1050 Hz mode, auto bandwidth, TX level |
| [REG_52](../registers/REG_52.md) | Found/lost thresholds, threshold mode, phase-shift / 134.4 Hz tail generation |
| [REG_0C](../registers/REG_0C.md) | RX status: CTC1 found, CTC2 (55 Hz) found, phase-shift type, interrupt pending |
| [REG_02](../registers/REG_02.md), [REG_3F](../registers/REG_3F.md) | Interrupt flags / enables: CTCSS found, CTCSS lost, tail found |
| [REG_68](../registers/REG_68.md) | CTCSS scan result (busy flag + tone counts) |
| [REG_2E](../registers/REG_2E.md) | Bits 9:8 TX gain 2 (12 / 6 / 0 / -6 dB, default 0 dB) |
| [REG_40](../registers/REG_40.md) | RF TX deviation, applies to sub-audible signals too |

## Fields (summary of the vendor definitions)

| Field | Meaning | Conf. | Sources |
|---|---|---|---|
| REG_07[15:13] = 0 | CTC1 slot; [12:0] = frequency word | DS | [S0466 p.4], [S0463 p.13] |
| REG_07[15:13] = 1 | CTC2 slot: tail detection, tone below 100 Hz | DS | [S0466 p.4], [S0463 p.13] |
| REG_07[15:13] = 3 | BK4829 only: CTC3 slot, 62 Hz tail detection (REG_0C[4] reports it) | DS | [S0486 p.5], [S0486 p.7] |
| REG_51[15] | 1 = enable TX CTCSS/CDCSS | DS | [S0466 p.19] |
| REG_51[12] | 1 = CTCSS mode, 0 = CDCSS mode | DS | [S0466 p.19] |
| REG_51[10] | 1 = 1050/4 Hz detection mode (CTC1 must hold 1050/4 = 262.5 Hz) | DS | [S0466 p.19] |
| REG_51[9], [8] | Auto CDCSS bandwidth (0 = enable) / auto CTCSS bandwidth (0 = enable) | DS | [S0466 p.19] |
| REG_51[6:0] | Sub-tone TX level (gain 1): 0 min .. 0x7F max | DS | [S0466 p.19] |
| REG_52[15] | 1 = enable tail generation (phase shift, or 134.4 Hz tail in CDCSS mode). BK4829 doc adds: on RX, writing 1 clears the phase-shift detector | DS | [S0466 p.19], [S0486 p.29] |
| REG_52[14:13] | Tail mode (only valid with [15] = 1): 00 = 134.4 Hz tail (CDCSS), 01/10/11 = 120/180/240 degree phase shift of the CTCSS tone | DS | [S0466 p.19] |
| REG_52[12] | Detection threshold mode: 0 = thresholds in 0.1 Hz units, 1 = about 0.1 % | DS | [S0466 p.20] |
| REG_52[11:6] | CTCSS "found" threshold (reset 10) | DS | [S0466 p.20] |
| REG_52[5:0] | CTCSS "lost" threshold (reset 15) | DS | [S0466 p.20] |
| REG_0C[11] | CTC2 (55 Hz) received | DS | [S0466 p.6] |
| REG_0C[10] | CTC1 received | DS | [S0466 p.6] |
| REG_0C[13:12] | Phase-shift tail received: 00 none, 01 = 120, 10 = 180, 11 = 240 degrees | DS | [S0466 p.6] |
| REG_68[15] | CTCSS scan indicator: 1 = busy, 0 = found | DS | [S0466 p.22] |
| REG_68[12:0] | Measured tone, counts; Hz = counts / 20.64888 (13/26 MHz) | DS | [S0466 p.22] |

The REG_52 reset value is 0x028F (found 10, lost 15, 0.1 Hz mode, no tail). [S0466 p.25-26] DS.

## Formulas

| Quantity | Formula | Conf. | Sources |
|---|---|---|---|
| CTC1 word, 13/26 MHz crystal | `word = f_Hz * 20.64888` | DS | [S0463 p.13], [S0466 p.4] |
| CTC1 word, 12.8/19.2/25.6/38.4 MHz crystal | `word = f_Hz * 20.97152` | DS | [S0463 p.13] |
| CTC2 (tail) word, 13/26 MHz | `word = 25391 / f_Hz` (vendor code derives it as 6500000/256/f) | DS | [S0463 p.13], [S0086 src/bk_driver.c#L143-L147] |
| CTC2 (tail) word, other crystals | `word = 25000 / f_Hz` | DS | [S0463 p.13] |
| 1050 Hz detect mode | CTC1 holds 1050/4 = 262.5 Hz, i.e. word 5420 (0x152C); REG_51[10] = 1 | DS | [S0463 p.13], [S0001 driver/bk4819.c#L241-L266] |
| Scan readback | `f_Hz = REG_68[12:0] / 20.64888` (BK4819 doc; BK4829 measured about 20.38 counts/Hz, see Variants) | DS | [S0466 p.22] |

Integer forms used by firmware, with their rounding (the sources differ by at most 1 LSB = 0.05 Hz):

| Form | Rounding | Sources | Conf. |
|---|---|---|---|
| `word = (f_dHz * 2065) / 1000` (f in 0.1 Hz units) | truncates | [S0001 driver/bk4819.c#L241-L266] | SINGLE |
| `word = (f_dHz * 206488 + 50000) / 100000` | rounds to nearest | [S0002 driver/bk4819.c#L1508-L1565], [S0005 App/driver/bk4829.c#L586] | SINGLE |
| `word = f_dHz * 1032444 / 500000` | truncates | [S0235 nicfw/bk4819/subtone.c#L53-L56] | SINGLE |
| `word = f_dHz * 0x32699 / 100000` (= 2.06489) | truncates | [S0070 docs/bk4819-regwrites.md#L20] | SINGLE |

Of the 50 standard tones (67.0 .. 254.1 Hz), the truncating `*2065/1000` form and the rounding form
disagree on 19 tones by 1 LSB (for example 71.9 Hz: 1484 vs 1485). Derived by computing both
forms over the S0001 tone table [S0001 dcs.c#L21-L35]. INFER

Standard tone table, in 0.1 Hz units (identical in S0001's `CTCSS_Options` and nicFW's table; S0001 stores
the numbers as hex): 670 693 719 744 770 797 825 854 885 915 948 974 1000 1035 1072 1109 1148 1188 1230 1273
1318 1365 1413 1462 1514 1567 1598 1622 1655 1679 1713 1738 1773 1799 1835 1862 1899 1928 1966 1995 2035 2065
2107 2181 2257 2291 2336 2418 2503 2541. [S0001 dcs.c#L21-L35], [S0235 nicfw/bk4819/subtone.h#L17-L23] MULTI

## Procedure

### TX tone (continuous with the transmission)

1. Write REG_51 with TX enable (bit 15) and CTCSS mode (bit 12) set, bit 13 clear, plus the level in
   bits 6:0. Stock K5 firmware writes `REG_51 = 0x904A` (level 0x4A = 74, auto bandwidth bits 9:8 = 0);
   the vendor reference driver writes `0x9000 | 0x45`; RT-890 and RT-470X stock write `0x9000 | gain`
   with a per-band/calibration gain. Level is board/calibration dependent. [S0001 driver/bk4819.c#L241-L266], [S0086 src/bk_driver.c#L137-L141], [S0225 driver/bk4819.c#L545-L549], [S0070 docs/bk4819-regwrites.md#L195-L197] MULTI
2. Write REG_07 with `(0 << 13) | word`, word from the CTC1 formula. [S0463 p.13] DS
3. The tone is then generated for as long as the chip is in TX mode and REG_51[15] stays 1. The
   modulation depth of the tone follows REG_40 (shared with voice) and the REG_51 level.
   [S0463 p.10], [S0463 p.13] DS
4. To stop the sub-tone write `REG_51 = 0x0000`. [S0086 src/bk_driver.c#L159-L162], [S0001 driver/bk4819.c#L540-L543] MULTI

At each TX start the stock firmware rewrites REG_52 to its base value (`0x028F`) so that a previous tail request is
cleared: vendor `RF_Txon` comment "set bit 15 = 0 to clear ctcss/cdcss tail", S0001 `TxOn_Beep`, RT-890 `EnableTX`.
[S0086 src/bk_driver.c#L384-L390], [S0001 driver/bk4819.c#L532-L538], [S0225 driver/bk4819.c#L590-L599] MULTI

### RX detection

1. Write REG_51 with the CTCSS mode config as for TX (stock K5 keeps `0x904A`, i.e. the TX-enable bit is
   also set on RX; the BK4829 Ferrite driver deliberately leaves bit 15 clear on RX: `1<<12 | 74`).
   [S0001 driver/bk4819.c#L241-L266], [S0084 drivers/bk4829/src/lib.rs#L507-L512] SINGLE
2. Write REG_07 with the CTC1 word of the tone to listen for. [S0001 radio.c#L557] SINGLE
3. Optionally write REG_07 again with `0x2000 | tail_word` to program the CTC2 (55 Hz tail) slot
   (see Tail below); each write goes to the slot named in bits 15:13, so both slots coexist.
   [S0001 radio.c#L558], [S0463 p.13] MULTI
4. Enable interrupts in REG_3F: CTCSS found (bit 7), CTCSS lost (bit 6), tail found (bit 10)
   (stock RX mask with a CTCSS channel: tail, CTCSS found/lost, squelch found/lost = 0x04CC).
   [S0001 radio.c#L549-L565] SINGLE
5. Result: REG_0C[10] = 1 while CTC1 is detected. Detection thresholds are REG_52[11:6] (found) and
   REG_52[5:0] (lost). Stock leaves 10/15; the RT-890 firmware also writes `REG_52 = 0x823F` for a tail
   request (thresholds 8/63); S0002 documents a 55 Hz tail profile of 17/47 and a "found 13 / lost 18" profile to reduce false
   triggers while searching tones; Ferrite on BK4829 writes `REG_52 = 0x0292` (found 10, lost 18) on RX.
   [S0002 driver/bk4819.c#L1395-L1461], [S0225 driver/bk4819.c#L553], [S0084 drivers/bk4829/src/lib.rs#L507-L512] SINGLE
6. With no CTCSS programmed on the channel, stock still programs CTC1 = 67.0 Hz and the 55 Hz tail detector and
   enables only the tail-found interrupt (plus squelch), so that end-of-transmission tails mute the audio on
   tone-less channels. [S0001 radio.c#L566-L574], [S0002 radio.c#L866-L873] MULTI

### NOAA 1050 Hz tone detection

REG_51 = `0x944A` (CTCSS mode, 1050/4 Hz detection bit 10 set, level 74) and `REG_07 = 0x152C` (2625 in 0.1 Hz
units through the K5 formula). Interrupt mask: CTCSS found + CTCSS lost + squelch found/lost.
[S0001 driver/bk4819.c#L241-L266], [S0001 radio.c#L583-L591], [S0463 p.13] MULTI

## Tail elimination

A "tail" is a short marker at the end of a transmission that lets the receiver mute before the carrier drops
(avoids the squelch crash). Three forms exist.

| Form | TX action | RX detection | Conf. | Sources |
|---|---|---|---|---|
| 55 Hz tone (CTC55) | CTC1 slot rewritten to 55 Hz: `REG_07 = 0x046F`; keep REG_51 as in CTCSS TX (`0x904A`) | CTC2 slot = 55 Hz, flag REG_0C[11], REG_02[10] | MULTI | [S0001 driver/bk4819.c#L708-L727], [S0001 driver/bk4819.c#L735-L739], [S0086 src/bk_driver.c#L256-L264], [S0225 driver/bk4819.c#L542-L558] |
| Phase shift 120/180/240 | `REG_52 = 0x028F` with bit 15 set and mode in 14:13: 120 = `0xA28F`, 180 = `0xC28F`, 240 = `0xE28F` (the CTCSS tone must already be running) | REG_0C[13:12] non-zero, REG_02[10] | MULTI | [S0001 driver/bk4819.c#L708-L727], [S0086 src/bk_driver.c#L252-L282], [S0463 p.12-14] |
| 134.4 Hz tail (CDCSS channels) | `REG_52 = 0x828F` | tail interrupt REG_02[10] | MULTI | [S0001 driver/bk4819.c#L708-L727], [S0086 src/bk_driver.c#L252-L282] |

Details and numbers:

- Words for the 55 Hz tail: 55 Hz x 20.64888 = 1135.7, written as 1135 = 0x046F by BK4819 sources (S0001, S0086, S0225,
  S0005). Ferrite's BK4829 stock capture uses 1137 = 0x0471. [S0001 driver/bk4819.c#L708-L727], [S0225 driver/bk4819.c#L551], [S0086 src/bk_driver.c#L256-L264], [S0084 drivers/bk4829/src/tx.rs#L140-L151] MULTI
- The vendor driver also defines two more tail tones: CTC259 = `REG_07 = 0x14E4` (259 Hz) and CTC45 =
  `REG_07 = 0x03A1` (45 Hz). [S0086 src/bk_driver.c#L256-L264] SINGLE
- Hold time after requesting the tail before dropping the carrier: stock K5 waits 200 ms (`RADIO_EnableCxCSS`), the RT-890
  waits 250 ms, the vendor `RF_Call` example waits 300 ms; Ferrite notes the BK4829 stock firmware keeps the carrier up 400 ms.
  [S0001 radio.c#L806-L819], [S0225 driver/bk4819.c#L542-L558], [S0086 src/bk_driver.c#L364-L366], [S0084 drivers/bk4829/src/tx.rs#L138-L139] MULTI
- RX detection of the 55 Hz tail: write `REG_07 = 0x2000 | round(25391/55)`. S0001 uses 462 (`0x21CE`), Ferrite uses 461
  (`0x21CD`, "stock"). See conflicts. [S0001 driver/bk4819.c#L268-L272], [S0084 drivers/bk4829/src/lib.rs#L531-L534] CONFLICT ([C016](../../conflicts.md#c016))
- On RX the tail-found interrupt (REG_02[10]) fires for 55 Hz, 120/180/240 degree phase shifts and the CDCSS
  134.4 Hz tail alike; the handler then reads REG_0C[13:12] to learn the phase type. S0002 records that with the
  phase-shift build option it does not use CTC2 on RX and relies on the phase-shift detector instead.
  [S0463 p.14], [S0002 app/app.c#L1066-L1073], [S0002 radio.c#L876-L882] SINGLE

## Scan / frequency readback

1. Put the chip in RX on the frequency of interest and set the scan configuration: `REG_51 = 0x0300` (TX CTCSS off,
   CDCSS mode, auto bandwidth off for both detectors); stock K5, RT-890 and RT-470X all write 0x0300 before scanning.
   [S0001 driver/bk4819.c#L791-L805], [S0225 driver/bk4819.c#L614-L618], [S0070 docs/bk4819-regwrites.md#L203] MULTI
2. Poll REG_68[15]: 1 = still measuring, 0 = a CTCSS tone was found. Then read REG_68[12:0].
   [S0463 p.37-38], [S0466 p.22] DS
3. Convert: `f_Hz = counts / 20.64888`. Stock K5 computes 0.1 Hz units as `counts * 4843 / 10000`
   (integer truncation), then snaps to the nearest standard tone; nicFW compares the raw count against a table of
   measured raw values with a tolerance of +/-20 counts (for example 88.5 Hz reads back 0x0723 = 1827, 254.1 Hz reads 0x147E = 5246).
   [S0001 driver/bk4819.c#L761-L779], [S0001 dcs.c#L121-L142], [S0235 nicfw/bk4819/subtone.h#L25-L30], [S0235 nicfw/bk4819/subtone.c#L173-L186] MULTI
4. For CDCSS in the same scan see [cdcss.md](cdcss.md). The same detectors also report the frequency counter
   (REG_0D/REG_0E, REG_32[0]); REG_32[15:14] sets the scan time 0.2/0.4/0.8/1.6 s. [S0463 p.37] DS

## Variants between implementations

| Topic | Variant | Sources |
|---|---|---|
| TX level (REG_51[6:0]) | K5 stock 74 (CTCSS), 51 (CDCSS); vendor ref 0x45 / 0x3D; RT-890/RT-950/K1 take it from calibration data | [S0001 driver/bk4819.c#L211-L266], [S0086 inc/bk_include.h#L51-L52], [S0083 manual/16-tones.md#L34] |
| REG_51 auto bandwidth bits | K5 stock 0 (auto on); S0002 sets bits 9:8 = 1 for CDCSS; nicFW sets bit 8 = 1 for CTCSS | [S0001 driver/bk4819.c#L211-L239], [S0002 driver/bk4819.c#L1463-L1506], [S0235 nicfw/bk4819/subtone.c#L45-L69] |
| BK4829 CTCSS scan scale | about 20.38 counts/Hz measured vs documented 20.64888 | [S0083 manual/22-tone-search-counter.md#L31], [S0084 drivers/bk4829/src/lib.rs#L669-L674] |
| BK4829 extra slot | CTC3 (REG_07 mode 3, 62 Hz tail) and REG_0C[4]; stock K1 init writes `REG_07 = 0x61CE` (mode 3, word 462) | [S0486 p.5], [S0486 p.7], [S0005 App/driver/bk4829.c#L196] |
| BK4829 tail word | `REG_07 = 0x0471` (Ferrite stock capture) vs `0x046F` | [S0084 drivers/bk4829/src/tx.rs#L140-L151] SINGLE |

## Open questions

- REG_51 bit 7 is written as 1 by RT-470X stock for DCS (`0x8080`); its meaning is undocumented. [S0070 docs/bk4819-regwrites.md#L197]
- Exact settling time of the scan detectors before REG_68 is valid (stock waits a few hundred ms; vendor lists 0.2-1.6 s scan windows for the frequency counter only).
- Ferrite's driver comment says the CTC1 detector "finds the 55 Hz tail instead" after the CTC2 write on BK4829, i.e. the slots may not coexist there; unverified. [S0084 drivers/bk4829/src/lib.rs#L505-L506]
- Whether REG_51[15] must be set during RX for the CTC1 detector to run (stock sets it; the BK4829 Ferrite driver clears it, bench-unconfirmed there). [S0084 drivers/bk4829/src/lib.rs#L507-L512]

See also (source conflicts): [C039](../../conflicts.md#c039) CTC1 word and tone-generator word rounding; [C049](../../conflicts.md#c049) REG_68 CTCSS scan readout scale.
