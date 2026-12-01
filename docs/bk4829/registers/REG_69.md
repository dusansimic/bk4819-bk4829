---
reg: 0x69
chip: bk4829
name: CDCSS scan result (high)
access: R
reset: unknown
documented_by_vendor: true
---

# REG_69: CDCSS scan result (high)

Read-only: bit 15 = CDCSS scan busy (1 = busy, 0 = found), bit 14 = code length (1 = 24 bit, 0 = 23 bit), bits 11:0 = high 12 bits of the detected code [S0486 p.34]. The low 12 bits are in REG_6A.

BK4819 equivalent: same ([REG_69](../../bk4819/registers/REG_69.md)). Identical definition [S0466 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CDCSS_SCAN_BUSY | R | - | CDCSS Scan Indicator. 1=Busy; 0=Found. | DS | [S0486 p.34] |
| 14 | CDCSS_24BIT | R | - | 23 or 24 bit CDCSS Indicator. 1=24 bit; 0=23 bit. | DS | [S0486 p.34] |
| 11:0 | CDCSS_HI | R | - | CDCSS High 12 bits. | DS | [S0486 p.34] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Read together with REG_6A after clearing busy [S0084 drivers/bk4829/src/lib.rs#L548-L558], [S0005 App/driver/bk4829.c#L1560]. MULTI

