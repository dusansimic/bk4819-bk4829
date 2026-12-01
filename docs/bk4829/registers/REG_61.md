---
reg: 0x61
chip: bk4829
name: Signal-to-noise indicator
access: R
reset: unknown
documented_by_vendor: false
---

# REG_61: Signal-to-noise indicator

Not in the vendor table. A Rust driver reads bits 7:0 as the signal-to-noise indicator [S0170 src/drivers/src/bk4829.rs#L544-L545]. No reset value is listed.

BK4819 equivalent: no equivalent ([REG_61](../../bk4819/registers/REG_61.md)). Not documented in the BK4819 manual either.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | SNR | R | - | Signal-to-noise indicator (kernel driver reads bits 7:0) | SINGLE | [S0170 src/drivers/src/bk4829.rs#L544-L545] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only one source reads this register; the function is from its documentation comment. SINGLE

See also (source conflicts): [C031](../../conflicts.md#c031) REG_61 SNR byte.
