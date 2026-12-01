---
reg: 0x39
chip: bk4819
name: RF frequency, high word
access: RW
reset: 0x0271
documented_by_vendor: true
---

# REG_39: RF frequency word, high 16 bits

High word of the frequency in 10 Hz units; see [REG_38](REG_38.md) for the formula, example and usage. Only 11 bits of the high word are needed (the frequency scanner result has 11 bits). [S0466 p.14] [S0463 p.28]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_HI | RW | 0x0271 | upper 16 bits of the frequency in 10 Hz units | DS | [S0466 p.14], [S0463 p.28] |

## Values used in practice

Written as (f >> 16) & 0xFFFF straight after REG_38 (or before it in nicFW, TD-H3, the ESP32 airband firmware and nicAI950). [S0001 driver/bk4819.c#L324] [S0086 src/bk_driver.c#L134] [S0235 nicfw/bk4819/bk4819.c#L136] MULTI

## Notes

- Register order between REG_38 and REG_39 is not specified by Beken; both orders work in the firmwares cited on [REG_38](REG_38.md).
