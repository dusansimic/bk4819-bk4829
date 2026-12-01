---
reg: 0x06
chip: bk4819
name: AGC-related undocumented write word
access: W
reset: unknown
documented_by_vendor: false
---

# REG_06: AGC-related undocumented write word

Not documented by Beken (default-value table: "-"). It is written eight times in a row, with a counter in the top bits, only inside the alternative "AGC mode 1" setup of the Beken reference driver and its derivatives. The purpose is unknown; it sits next to REG_7B/7C/20 writes of the same routine. [S0466 p.25] [S0086 src/bk_driver.c#L83-L104] [S0001 driver/bk4819.c#L181-L197]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:13 | INDEX | W | - | loop counter 0..7 in the reference driver; bit 13 is then overwritten by the constant below | SINGLE | [S0086 src/bk_driver.c#L93-L94] |
| 14:7 | CONST_4A | W | - | constant 0x4A (74), written as 0x4A shifted left 7 | MULTI | [S0086 src/bk_driver.c#L94], [S0003 driver/bk4819.c#L265] |
| 6:0 | CONST_36 | W | - | constant 0x36 (54) | MULTI | [S0086 src/bk_driver.c#L94], [S0003 driver/bk4819.c#L265] |

The constant part equals 0x2536 once OR-ed (0x4A << 7 = 0x2500). Because 0x4A << 7 already has bit 13 set, the counter's lowest bit is lost: the eight writes produce only four distinct values 0x2536, 0x6536, 0xA536, 0xE536 (each twice). DualTachyon's code notes this as a suspected bug. [S0001 driver/bk4819.c#L194-L195] INFER (computed from the expressions)

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (i<<13 or 0x2500) + 0x36, i = 0..7 | AGC "mode 1" setup, after REG_7B = 0x318C, REG_7C = 0x595E, REG_20 = 0x8DEF; never used by the default init | MULTI | [S0001 driver/bk4819.c#L184-L196], [S0086 src/bk_driver.c#L83-L94] |
| (i & 7) << 13 or 0x0E << 7 or 0x41 | TinyRT Arduino library variant with different constants (0x0741 base) | SINGLE | [S0009 src/BK4819.cpp#L691] |

## Notes

- The Beken-reference routine and DualTachyon's firmware agree except for the shift expression; DualTachyon's forks (OneOfEleven, egzumer, F4HWN) later replaced the expression with the reference form. [S0002 driver/bk4819.c#L404], [S0003 driver/bk4819.c#L265]
- The stock Quansheng firmware decompile reaches the same routine (writes REG_13/12/11/10/14 then REG_20), but the literal in the decompile is unresolved, so it does not confirm the REG_06 constant. [S0086 src/bk4819_ll.c#L1099-L1125]
- See [REG_20](REG_20.md) and [REG_10..14](REG_10.md) for the other writes of the routine.
