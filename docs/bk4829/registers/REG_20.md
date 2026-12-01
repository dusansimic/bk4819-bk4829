---
reg: 0x20
chip: bk4829
name: Reserved (reset value only)
access: unknown
reset: 0x0000
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_20: Reserved (reset value only)

Not described by the vendor; reset 0x0000 [S0486 p.38]. A commented-out BK4819 AGC experiment wrote 0x8DEF here; no BK4829 firmware writes it.

BK4819 equivalent: same ([REG_20](../../bk4819/registers/REG_20.md)). Reset value only; identical (0x0000) on the BK4819 [S0466 p.25].

Reset value (whole word): 0x0000 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (unknown) | unknown | - | No source describes the fields of this register | - | - |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

