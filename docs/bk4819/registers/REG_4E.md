---
reg: 0x4E
chip: bk4819
name: Squelch delays and glitch threshold (open)
access: RW
reset: 0x6F08
documented_by_vendor: true
---

# REG_4E: Squelch open/close delay and glitch threshold for squelch = 1

Holds the squelch-open delay, squelch-close delay and the glitch threshold for squelch open. Reset 0x6F08 [S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13:11 | SQ_OPEN_DELAY | RW | 0b101 | "Squelch = 1 delay setting" (vendor: 5 ms units; K5 code treats it as 0..7) | DS | [S0466 p.18], [S0003 driver/bk4819.c#L728-L741] |
| 10:9 | SQ_CLOSE_DELAY | RW | 0b11 | "Squelch = 0 delay setting" (vendor writes the default as 0b111, a 3-bit value for a 2-bit field, see conflicts; K5 code treats it as 0..3) | CONFLICT ([C026](../../conflicts.md#c026)) | [S0466 p.18], [S0471 p.11], [S0003 driver/bk4819.c#L728-L741] |
| 7:0 | GLITCH_THR_OPEN | RW | 0x08 | Glitch threshold for squelch = 1 (open) | DS | [S0466 p.18], [S0463 p.26] |
| 15:14, 8 | (undocumented) | RW | 0b01, 1 | "???" in K5 code; reset 0x6F08 has bits 15:14 = 01 and bit 8 = 1 | SINGLE | [S0003 driver/bk4819.c#L728-L741] |

BK4829 differs: delays are 4-bit fields at <15:12> (0b0110) and <11:8> (0b1111) [S0486 p.27] DS.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6F00 \| open_glitch | Squelch set-up: keeps default delays (bits 13:11 = 101, 10:9 = 11) | MULTI | [S0001 driver/bk4819.c#L332], [S0086 src/bk_driver.c#L37], [S0086 inc/bk_include.h#L88] |
| 0x6F15 | Stock RT-470X and RT-890 / C62 init: delay 5, glitch threshold 0x15, "never changed again" | MULTI | [S0070 docs/core-reference.md#L258], [S0211 reconstructed/radio/bk4819.c#L178] |
| (1<<14)\|(5<<11)\|(6<<9)\|glitch = 0x6C00 \| glitch | egzumer: close delay written as 6<<9, which overlaps bit 11 (our arithmetic) | SINGLE | [S0003 driver/bk4819.c#L743-L747] |

## Notes

- Delay field semantics (vendor "5 ms" annotations) are only a hint; the unit is not otherwise documented [S0466 p.18] DS.
- Related: [REG_4D](REG_4D.md), [REG_4F](REG_4F.md), [REG_63](REG_63.md).
- The Chinese original of the application note (S0453) repeats the same two defaults, including 0b111 for the 2-bit close-delay field, so the oddity is in the vendor source and not a translation artefact. [S0453 p.14] DS

See also (source conflicts): [C027](../../conflicts.md#c027) REG_4D / REG_4E glitch thresholds reversed in the vendor demo.
