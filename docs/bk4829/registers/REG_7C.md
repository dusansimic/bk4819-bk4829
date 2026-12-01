---
reg: 0x7C
chip: bk4829
name: RSSI table (B)
access: RW
reset: 0x8000
documented_by_vendor: true
---

# REG_7C: RSSI table (B)

RSSI conversion table word [S0486 p.36]. Reset 0x8000 [S0486 p.39]. No BK4829 firmware writes it (the old BK4819 AGC strategy wrote 0x595E, commented out) [S0005 App/driver/bk4829.c#L350].

BK4819 equivalent: same ([REG_7C](../../bk4819/registers/REG_7C.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0x8000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RSSI_TABLE_B | RW | 0x8000 | RSSI conversion table word | DS | [S0486 p.36] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- See REG_7B. DS

