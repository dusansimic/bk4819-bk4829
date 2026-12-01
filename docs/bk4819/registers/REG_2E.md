---
reg: 0x2E
chip: bk4819
name: CTCSS/CDCSS TX gain 2
access: RW
reset: 0x0204
documented_by_vendor: true
---

# REG_2E: CTCSS/CDCSS transmit gain stage 2

A coarse gain applied after the fine gain of [REG_51](REG_51.md) bits 6:0. Bits 9:8 select 12, 6, 0 or -6 dB. The vendor prints the reset value as "0x10" which means binary 10 (0 dB): the whole-register reset 0x0204 has bits 9:8 = 10. [S0466 p.9] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:8 | CxCSS_TX_GAIN2 | RW | 0b10 | 00 = 12 dB, 01 = 6 dB, 10 = 0 dB, 11 = -6 dB | DS | [S0466 p.9], [S0463 p.13] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0204 (reset value) | written in nicFW's init and the TD-H3 stock table | MULTI | [S0235 nicfw/bk4819/bk4819.h#L26], [S0125 fw/bk4819.c#L70] |

## Notes

- Not written by the DualTachyon lineage; CTC/DCS level is tuned only through REG_51[6:0].
- Same wording in the TRM, the application note and both V3 lists. [S0463 p.13] [S0454 p.3] [S0471 p.6]
