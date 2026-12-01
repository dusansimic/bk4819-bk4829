---
reg: 0x3A
chip: bk4829
name: Undocumented register 3A
access: unknown
reset: 0x049A
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_3A: Undocumented register 3A

Not described by the vendor; reset 0x049A [S0486 p.39]. The RT-950 Pro start-up table writes 0x9A7C [S0084 drivers/bk4829/src/lib.rs#L125], [S0096 src/drivers/bk4829.c#L207]; K1 stock does not.

BK4819 equivalent: same. Reset value only; identical on the BK4819 [S0466 p.26].

Reset value (whole word): 0x049A [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | UNDOC_3A | RW | 0x049A | RT-950 Pro start-up writes 0x9A7C | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L125] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9A7C | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L207], [S0084 drivers/bk4829/src/lib.rs#L125] |

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS

