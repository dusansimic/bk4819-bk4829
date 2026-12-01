---
reg: 0x08
chip: bk4819
name: CDCSS code word halves
access: W
reset: unknown
documented_by_vendor: true
---

# REG_08: CDCSS code word (low / high 12 bits)

The 23/24-bit CDCSS code is written in two 12-bit halves. Bit 15 selects which half the written value is stored into. [S0466 p.5] [S0463 p.13]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | HALF_SELECT | W | - | 1 = the 12 bits are the high half, 0 = the low half | DS | [S0466 p.5], [S0463 p.13] |
| 14:12 | (unused) | W | - | written as 0 | INFER | [S0001 driver/bk4819.c#L237-L238] (values masked to 12 bits) |
| 11:0 | CODE12 | W | - | 12-bit half of the CDCSS code word | DS | [S0466 p.5] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 \| (code & 0xFFF), then 0x8000 \| ((code >> 12) & 0xFFF) | low half first, then high half; code is the 23-bit Golay codeword (24-bit variant selected in REG_51 bit 11) | MULTI | [S0001 driver/bk4819.c#L237-L238], [S0086 src/bk_driver.c#L155-L156], [S0070 docs/bk4819.md#L218-L219], [S0195 drivers/bk4819.c#L175-L184] |

## Notes

- The write order low-then-high is identical in every implementation read; nothing says the opposite order fails. INFER
- The CDCSS set-up also needs [REG_07](REG_07.md) (baud word) and REG_51 (enable, CDCSS mode, polarity); see the CDCSS feature page.
- Read-back of a detected code uses REG_69/REG_6A (high/low 12 bits), not this register. [S0463 p.38] DS
