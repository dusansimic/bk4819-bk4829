---
reg: 0x25
chip: bk4829
name: Undocumented register 25
access: unknown
reset: 0xC1BA
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_25: Undocumented register 25

Not described by the vendor; reset 0xC1BA [S0486 p.38]. The RT-950 Pro start-up table writes the same value [S0084 drivers/bk4829/src/lib.rs#L125], [S0096 src/drivers/bk4829.c#L206]; K1 firmware does not write it.

BK4819 equivalent: same ([REG_25](../../bk4819/registers/REG_25.md)). Reset value only; identical on the BK4819 [S0466 p.25].

Reset value (whole word): 0xC1BA [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | UNDOC_25 | RW | 0xC1BA | RT-950 Pro start-up writes the reset value 0xC1BA | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L125] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xC1BA | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L206], [S0084 drivers/bk4829/src/lib.rs#L125] |

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

