---
reg: 0x3C
chip: bk4829
name: Crystal frequency, high 8 bits and mode
access: RW
reset: 0x4F88
documented_by_vendor: true
---

# REG_3C: Crystal frequency, high 8 bits and mode

Bits 15:8 are the high 8 bits of the crystal-frequency word (see REG_3B), bits 7:6 select the crystal mode: 00 = 13 MHz, 01 = 19.2 MHz, 10 = 26 MHz, 11 = 38.4 MHz [S0486 p.21]. Reset 0x4F88 [S0486 p.39]. K1 stock re-writes 0x4F88 after the trim [S0046 openocd/fw_annotated.c#L13386].

BK4819 equivalent: same ([REG_3C](../../bk4819/registers/REG_3C.md)). Identical definition and reset value [S0466 p.14].

Reset value (whole word): 0x4F88 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | XTAL_FREQ_HI | RW | 0x4F | Crystal frequency high 8 bits | DS | [S0486 p.21] |
| 7:6 | XTAL_MODE | RW | 0b10 | Crystal mode: 00 = 13 MHz, 01 = 19.2 MHz, 10 = 26 MHz, 11 = 38.4 MHz | DS | [S0486 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4F88 | stock firmware write | SINGLE | [S0046 openocd/fw_annotated.c#L13386] |

## Notes

- Selects which frequency-word constants apply (20.64888 / 10.32444 for 13/26 MHz, 20.97152 / 10.48576 for the other crystals), see REG_07, REG_71. DS (vendor formulas)
- The K1 armel driver leaves this register untouched (write commented out) [S0005 App/settings.c#L639]. SINGLE

See also (source conflicts): [C004](../../conflicts.md#c004) Band-pass constant for a 38.4 MHz crystal (0x261C vs 0x271C).
