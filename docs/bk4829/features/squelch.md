# Squelch (BK4829)

## Summary

Thresholds (REG_78 RSSI, REG_4F ex-noise, REG_4D / REG_4E<7:0> glitch), indicators (REG_67,
REG_65, REG_63) and the squelch result bit (REG_0C<1>) are the same as on the BK4819. The two
squelch delay fields moved: BK4819 documents them at REG_4E<13:11> (open) and <10:9> (close);
BK4829 documents REG_4E<15:12> (open) and <11:8> (close). The reset value 0x6F08 is the same on
both chips, so drivers that write a fixed 0x6F00 + glitch behave identically; only code that
changes the delay must use the BK4829 bit positions. BK4819 page
`docs/bk4829/features/squelch.md`: **applies except REG_4E delay fields** (and REG_77, see below).
[S0486 p.27] [S0466 p.18] [S0486 p.39] [S0466 p.26] DS

## Registers involved

[REG_4D](../registers/REG_4D.md), [REG_4E](../registers/REG_4E.md), [REG_4F](../registers/REG_4F.md),
[REG_78](../registers/REG_78.md), [REG_63](../registers/REG_63.md), [REG_65](../registers/REG_65.md),
[REG_67](../registers/REG_67.md), [REG_0C](../registers/REG_0C.md), [REG_02](../registers/REG_02.md) / [REG_3F](../registers/REG_3F.md)
bits 3:2, [REG_77](../registers/REG_77.md).

| Register | Field | Meaning | Reset | Conf. | Sources |
|---|---|---|---|---|---|
| REG_4D | <7:0> | glitch threshold for squelch = 0 (close) | 0xA020 | DS | [S0486 p.27] [S0486 p.38] |
| REG_4E | <15:12> | squelch = 1 (open) delay setting | 0b0110 | DS | [S0486 p.27] |
| REG_4E | <11:8> | squelch = 0 (close) delay setting | 0b1111 | DS | [S0486 p.27] |
| REG_4E | <7:0> | glitch threshold for squelch = 1 (open) | 0x08 (reg 0x6F08) | DS | [S0486 p.27] [S0486 p.39] |
| REG_4F | <14:8> / <6:0> | ex-noise threshold for squelch = 0 / = 1 | 0x2F / 0x2E | DS | [S0486 p.27] |
| REG_78 | <15:8> / <7:0> | RSSI threshold for squelch = 1 / = 0, 0.5 dB per step | 0x48 / 0x46 | DS | [S0486 p.37] [S0486 p.39] |
| REG_0C | <1> | squelch result 1 = link, 0 = loss | read only | DS | [S0486 p.8] |
| REG_77 | <15:8> | BK4819 only: squelch mode select (0x88/0xA8 RSSI+noise+glitch, 0xAA RSSI+glitch, 0xCC RSSI+noise, 0xFF RSSI); BK4829 table has no REG_77 | A8FF | DS | [S0466 p.23] [S0486 p.39] |

BK4819 REG_4E for comparison: <13:11> open delay (reset 0b101), <10:9> close delay (reset
"0b111", a 2-bit field in the vendor text), "5 ms" annotation; the same word 0x6F08 decodes as open 6 /
close 15 on BK4829. [S0466 p.18] [S0463 p.26] DS

## Stock values written

| Firmware | REG_4D | REG_4E | REG_4F | REG_78 | Conf. | Sources |
|---|---|---|---|---|---|---|
| RT-950 Pro stock init | 0xA004 | 0x3815 (open 3, close 8, glitch 0x15) | 0x3F3B | per calibration table | MULTI | [S0214 source/custom/voice_rx.hpp#L22] [S0084 drivers/bk4829/src/lib.rs#L122-L130] [S0147 Source/radio.c#L24-L25] |
| K1 stock (squelch setup) | 0xA000 + close glitch | 0x6F00 + open glitch | (close noise << 8) + open noise | (open RSSI << 8) + close RSSI | MULTI | [S0046 openocd/fw_annotated.c#L19499-L19506] [S0005 App/driver/bk4829.c#L760-L840] |
| BK4819 K5 baseline | 0xA000 + close glitch | 0x6F00 + open glitch | same layout | same layout | SINGLE | [S0001 driver/bk4819.c#L330-L332] |
| RT-950 stock per-band RSSI offsets / hysteresis | n/a | n/a | REG_4F = n << 8 or (n - hysteresis), n from calibration bytes | open/close from calibration levels, less a band RSSI offset | SINGLE | [S0083 manual/12-squelch.md#L62] [S0083 manual/12-squelch.md#L64] |

K1 stock order inside the squelch setup: REG_70 = 0, REG_4D, REG_4E, REG_4F, REG_78, AF mute
(REG_47), then the receive turn-on. [S0005 App/driver/bk4829.c#L760-L840] [S0046 openocd/fw_annotated.c#L19499-L19506] MULTI

## Delay field behaviour

| Fact | Conf. | Sources |
|---|---|---|
| Ferrite changes the open delay only, with a read-modify-write of REG_4E<15:12>: stock's value 3 for ordinary receive, 0 while a scan step or priority look listens (a 50 ms scan step with delay 7 never stopped on a carrier; with 0 it stopped on 2 m). | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L440-L453] [S0083 manual/12-squelch.md#L68-L69] [S0083 manual/12-squelch.md#L116] |
| The same text of the Ferrite manual first says "bits 13-11, stock's 7" (SQL-17) and then corrects to REG_4E<15:12> with stock 3 (SQL-17.1); the correction is the later rule. | SINGLE | [S0083 manual/12-squelch.md#L68-L69] |
| kern writes REG_4E = 0x3800 + open glitch (open 3, close 8) citing the BK4829 table. | SINGLE | [S0170 src/drivers/src/bk4829.rs#L446-L449] |
| uvk6-reborn BK4829 backend recommends open 5, close 3 written through the BK4819 bit layout (so 0x6F00 + glitch, 1<<8 set) "as stock", and notes 1/1 also receives cleanly; the BK4819 backend of the same project uses 1 / 1. | SINGLE | [S0129 src/drivers/bk48x9/bk4829.c#L15-L19] [S0129 src/drivers/bk48x9/bk4829.c#L64-L67] [S0129 src/drivers/bk48x9/bk4819.c#L11] |

## Detecting squelch open

| Method | Fact | Conf. | Sources |
|---|---|---|---|
| Poll REG_0C<1> | Ferrite's stock-like path: open once the bit read open for 30 ms and at least two readings, closed after 100 ms and at least two readings, polled every 10 ms. | SINGLE | [S0083 manual/12-squelch.md#L77] |
| Interrupt events | K1-family firmware enables REG_3F bits 3 (squelch found) and 2 (squelch lost), reads REG_0C<0> then REG_02 and clears it (writes 0), as on K5. Names follow the vendor table: "Squelch Found" bit 3, "Squelch Lost" bit 2. | MULTI | [S0005 App/radio.c#L874] [S0084 drivers/bk4829/src/lib.rs#L492-L496] [S0486 p.3-4] |
| uvk6-reborn on K1 | REG_0C<1> "toggles on a strong signal" so it reports squelch from SQUELCH_LOST (audio open) and SQUELCH_FOUND (closed) events. Disagrees with Ferrite's polling (conflict C5). | CONFLICT ([C045](../../conflicts.md#c045)) | [S0129 src/drivers/bk48x9/css.c#L9-L12] [S0129 src/drivers/bk48x9/bk4829.c#L17-L19] |
| Software squelch | Ferrite option: RSSI (REG_67) and noise (REG_65) read each 10 ms against the same thresholds. Users found the chip decision worked better, bench showed the chip holds a weak 1 kHz tone open 2-10 times as long. | SINGLE | [S0083 manual/12-squelch.md#L70-L77] |

After a retune the first RSSI sample can still show the previous channel; K1 scanner and spectrum
code waits for the glitch count to drop under 200 (at most about 50 us) and discards one RSSI
read. [S0129 src/drivers/bk48x9/bk4829.c#L205-L212] [S0237 docs/bk4829-upstream-evidence.md] SINGLE

## Procedure: program squelch thresholds

1. Write REG_78 = (open RSSI << 8) | close RSSI. [S0084 drivers/bk4829/src/lib.rs#L437-L441] [S0005 App/driver/bk4829.c#L833] MULTI
2. Write REG_4F = ((close noise & 0x7F) << 8) | (open noise & 0x7F). [S0084 drivers/bk4829/src/lib.rs#L437-L441] MULTI
3. Read-modify-write REG_4D<7:0> = close glitch and REG_4E<7:0> = open glitch (K1 writes whole
   words 0xA000 + glitch and 0x6F00 + glitch). [S0084 drivers/bk4829/src/lib.rs#L437-L441] [S0005 App/driver/bk4829.c#L790-L825] MULTI
4. If the platform changes the open delay, read-modify-write REG_4E<15:12> only. [S0084 drivers/bk4829/src/lib.rs#L448-L453] SINGLE

Golden vectors: [../sequences/rx.md](../sequences/rx.md).

## Open questions

- Units of the delay fields (the BK4819 table mentions 5 ms, the BK4829 table gives none).
- REG_77: BK4829 stock writes it (0x88EF K1, 0xCCEF RT-950) but the table does not define it; the
  RT-950 value matches the BK4819 "RSSI + noise" mode word 0xCC. [S0214 source/custom/voice_rx.hpp#L22] [S0466 p.23] INFER

See also (source conflicts): [C014](../../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost); [C026](../../conflicts.md#c026) REG_4E squelch delay field layout (and the vendor "0b111" default).
