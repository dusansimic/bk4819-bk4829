---
reg: 0x3E
chip: bk4829
name: Band-select threshold
access: RW
reset: 0x8E6A
documented_by_vendor: true
---

# REG_3E: Band-select threshold

VCO band-selection threshold, about VCO maximum frequency / 96 / 640 [S0486 p.21]. Reset 0x8E6A (36458 -> 2.24 GHz by the formula) [S0486 p.39]. K1 and RT-950 Pro stock write 0x94C6 (38086 -> 2.34 GHz) at start-up [S0005 App/driver/bk4829.c#L182], [S0046 openocd/fw_annotated.c#L19423], [S0096 src/drivers/bk4829.c#L204], [S0084 drivers/bk4829/src/lib.rs#L125].

BK4819 equivalent: same ([REG_3E](../../bk4819/registers/REG_3E.md)). Identical definition and reset value [S0466 p.14].

Reset value (whole word): 0x8E6A [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | BAND_SELECT_THRESHOLD | RW | 0x8E6A (36458) | Band Selection Threshold. ~=VCO Max Frequency(Hz)/96/640 | DS | [S0486 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x94C6 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L182], [S0046 openocd/fw_annotated.c#L19423], [S0096 src/drivers/bk4829.c#L204], [S0084 drivers/bk4829/src/lib.rs#L125], [S0095 v7/board/bk4829.c#L202] |

## Notes

- Our arithmetic: 36458 x 96 x 640 = 2 239 979 520 Hz and 38086 x 96 x 640 = 2 340 003 840 Hz. INFER

See also (source conflicts): [C005](../../conflicts.md#c005) REG_3E value.
