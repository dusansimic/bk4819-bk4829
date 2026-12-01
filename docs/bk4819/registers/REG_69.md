---
reg: 0x69
chip: bk4819
name: CDCSS scan indicator and high 12 bits
access: R
reset: unknown
documented_by_vendor: true
---

# REG_69: CDCSS scan indicator, width flag, code high 12 bits

[S0466 p.22] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CDCSS_SCAN_BUSY | R | - | 1 = busy, 0 = found | DS | [S0466 p.22], [S0463 p.37] |
| 14 | CDCSS_24BIT | R | - | 1 = 24-bit CDCSS, 0 = 23-bit (marked "for BK4819v3" in the V3 lists) | DS | [S0466 p.22], [S0454 p.10] |
| 11:0 | CDCSS_HI12 | R | - | CDCSS code high 12 bits | DS | [S0466 p.22] |

## Practice

- Combined code word: `((REG_69 & 0xFFF) << 12) | (REG_6A & 0xFFF)`, read only when bit 15 = 0 [S0003 driver/bk4819.c#L1492-L1499], [S0001 driver/bk4819.c#L765-L770] MULTI.
- Stock reads 69/6A/68 in the same function [S0070 docs/bk4819-regwrites.md#L247-L255] SINGLE.

## Notes

- Related: [REG_6A](REG_6A.md), [REG_68](REG_68.md), [REG_08](REG_08.md).
