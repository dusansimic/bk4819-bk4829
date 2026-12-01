---
reg: 0x07
chip: bk4829
name: CTCSS / CDCSS frequency word
access: RW
reset: unknown
documented_by_vendor: true
---

# REG_07: CTCSS / CDCSS frequency word

One register holds four frequency control words; bits 15:13 select which one, bits 12:0 hold the word [S0486 p.4]. Mode 0 = CTC1 (CTCSS tone, word = f_Hz x 20.64888 for 13/26 MHz crystals or f_Hz x 20.97152 for 12.8/19.2/25.6/38.4 MHz); mode 1 = CTC2 (55 Hz tail detect, word = 25391 / f_Hz, or 25000 / f_Hz); mode 2 = CDCSS 134.4 Hz baud word (same scaling as CTC1); mode 3 = CTC3 (62 Hz tail detect, same scaling as CTC2) [S0486 p.4].

BK4819 equivalent: differs (see below) ([REG_07](../../bk4819/registers/REG_07.md)). Modes 0 to 2 are as documented for the BK4819 [S0466 p.4-5]; mode 3 (CTC3, 62 Hz tail) and the matching REG_0C bit 4 exist only in the BK4829 table.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:13 | MODE | RW | - | 0 = CTC1, 1 = CTC2 (55 Hz tail detect), 2 = CDCSS 134.4 Hz baud rate, 3 = CTC3 (62 Hz tail detect) | DS | [S0486 p.4] |
| 12:0 | FREQ_WORD | RW | - | Control word. CTC1 and CDCSS: f_Hz x 20.64888 (26 MHz family) or x 20.97152; CTC2 and CTC3 (below 100 Hz): 25391 / f_Hz (26 MHz family) or 25000 / f_Hz | DS | [S0486 p.4] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| CTC1 word = round(f_dHz x 20.64888 / 10) | CTCSS receive/transmit tone; f in tenths of Hz: `(f*206488+50000)/100000` | MULTI | [S0005 App/driver/bk4829.c#L586], [S0046 openocd/fw_annotated.c#L19588], [S0095 v7/board/bk4829.c#L589], [S0084 drivers/bk4829/src/lib.rs#L280-L282] |
| 0x0AD7 | Bit-rate word for CDCSS: 134.4 x 20.64888 = 2775 (mode 0 is used, not mode 2) | MULTI | [S0005 App/driver/bk4829.c#L524], [S0046 openocd/fw_annotated.c#L19540], [S0095 v7/board/bk4829.c#L602], [S0084 drivers/bk4829/src/lib.rs#L526] |
| 0x21CE | 55 Hz tail detect (mode 1, 25391/55 = 461.7, rounded to 462) | MULTI | [S0046 openocd/fw_annotated.c#L19630], [S0095 v7/board/bk4829.c#L593], [S0005 App/driver/bk4829.c#L609] |
| 0x21CD | 55 Hz tail detect (mode 1, 25391/55 truncated to 461), a Rust driver quoting RT-950 Pro stock V0.27 | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L533] |
| 0x046F | Tail-tone generation word: 55 Hz x 20.64888 = 1135.7, mode 0 (K1 stock) | MULTI | [S0005 App/driver/bk4829.c#L1455], [S0046 openocd/fw_annotated.c#L19661] |
| 0x0471 | Same tail tone as written by RT-950 Pro stock (1137) | SINGLE | [S0084 drivers/bk4829/src/tx.rs#L145], [S0083 manual/16-tones.md#L74] |
| 0x61CE | Written once in the K1 init table: mode 3, word 0x1CE (462, the 55 Hz constant) | MULTI | [S0005 App/driver/bk4829.c#L196], [S0046 openocd/fw_annotated.c#L19436], [S0095 v7/board/bk4829.c#L205] |

## Notes

- Every examined driver writes the CDCSS bit-rate word 0x0AD7 with mode 0 (CTC1), although the vendor table assigns mode 2 to the CDCSS baud word. Mode 2 is never used in any source. SINGLE (observation across the sources, not a datasheet statement)
- The 0x61CE init write uses mode 3 with the 55 Hz constant word; no source explains it. INFER
- A Rust driver found on a bench that the CTCSS scan detector in REG_68 counts at about 20.38 per Hz (not 20.64888) on the BK4829 [S0083 manual/22-tone-search-counter.md#L31], see REG_68. SINGLE

See also (source conflicts): [C015](../../conflicts.md#c015) REG_07 slot for the CDCSS 134.4 Hz baud word; [C016](../../conflicts.md#c016) 55 Hz tail words (REG_07 detect, TX tail, CTC2 coexistence).
