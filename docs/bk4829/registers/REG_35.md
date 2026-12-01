---
reg: 0x35
chip: bk4829
name: GPIO4-6 output type select
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_35: GPIO4-6 output type select

Three 4-bit selectors for GPIO6 (bits 11:8), GPIO5 (7:4) and GPIO4 (3:0), same coding as REG_34 [S0486 p.19]. Reset 0x0000 [S0486 p.39].

BK4819 equivalent: same ([REG_35](../../bk4819/registers/REG_35.md)). Identical definition [S0466 p.12].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:8 | GPIO6_OUT_TYPE_SEL | RW | 0x0 | GPIO6 (PIN28) Output Type Selection. The Definitions is the same as REG_34<3:0>. | DS | [S0486 p.19] |
| 7:4 | GPIO5_OUT_TYPE_SEL | RW | 0x0 | GPIO5 (PIN29) Output Type Selection. The Definitions is the same as REG_34<3:0>. | DS | [S0486 p.19] |
| 3:0 | GPIO4_OUT_TYPE_SEL | RW | 0x0 | GPIO4 (PIN30) Output Type Selection. The Definitions is the same as REG_34<3:0>. | DS | [S0486 p.19] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- No examined implementation writes this register. SINGLE

See also (source conflicts): [C010](../../conflicts.md#c010) GPIO numbering (pin to GPIOn label and register bits).
