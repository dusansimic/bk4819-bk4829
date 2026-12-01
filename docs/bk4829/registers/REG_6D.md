---
reg: 0x6D
chip: bk4829
name: AFC frequency error indicator
access: R
reset: unknown
documented_by_vendor: false
---

# REG_6D: AFC frequency error indicator

Not in the vendor table. A Rust driver reads it as a signed 16-bit AFC frequency-offset indicator [S0170 src/drivers/src/bk4829.rs#L583-L585]. No reset value is listed.

BK4819 equivalent: no equivalent ([REG_6D](../../bk4819/registers/REG_6D.md)). Not documented in the BK4819 manual either; BK4819 firmware also reads it as an AFC offset (other worker pages).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AFC_OFFSET | R | - | Signed AFC frequency-offset indicator | SINGLE | [S0170 src/drivers/src/bk4829.rs#L583-L585] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Only one BK4829 source reads this register. SINGLE

See also (source conflicts): [C033](../../conflicts.md#c033) REG_6D AFC read-back scale.
