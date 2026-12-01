---
reg: 0x2E
chip: bk4829
name: CTCSS/CDCSS TX gain 2
access: RW
reset: 0x9608
documented_by_vendor: true
---

# REG_2E: CTCSS/CDCSS TX gain 2

Bits 9:8 select the second gain stage for the CTCSS/CDCSS transmit tone, applied after Gain1 (REG_51[6:0]): 00 = +12 dB, 01 = +6 dB, 10 = 0 dB, 11 = -6 dB [S0486 p.13]. Reset 0x9608 [S0486 p.39] (bits 9:8 = 10b).

BK4819 equivalent: same ([REG_2E](../../bk4819/registers/REG_2E.md)). Same field definition [S0466 p.9]; reset differs. Reset differs: BK4829 0x9608 [S0486 p.39] vs BK4819 0x0204 [S0466 p.25].

Reset value (whole word): 0x9608 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:8 | CXCSS_TX_GAIN2 | RW | 0x10 | CTCSS/CDCSS Tx Gain2 Tuning (after Gain1). 00=12dB; 01=6dB; 10=0dB; 11=-6dB | DS | [S0486 p.13] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- No examined implementation writes this register. SINGLE
- Reset inconsistency inside the vendor document: the field table gives bits 9:8 a reset of 0x10, but the full-word default table implies 0x2 for the same bits [S0486 p.13], [S0486 p.39]. CONFLICT (see [C053](../../conflicts.md#c053), topic "REG_2E reset").

