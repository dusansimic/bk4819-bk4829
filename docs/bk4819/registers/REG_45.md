---
reg: 0x45
chip: bk4819
name: TX 300 Hz AF response coefficient (part 2)
access: RW
reset: 0x31A9
documented_by_vendor: true
---

# REG_45: TX 300 Hz AF response coefficient 2

Second coefficient of the 300 Hz TX audio response (pair with [REG_44](REG_44.md)); reset 0x31A9 [S0466 p.17][S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TX_AF_300HZ_B | RW | 0x31A9 | 300 Hz AF response coefficient for TX | DS | [S0466 p.17] |

## Values used in practice

See the pair table in [REG_44](REG_44.md#values-used-in-practice-reg_44--reg_45-pairs): 0x3201 in stock RT-470X init [S0070 docs/bk4819-regwrites.md#L173-L174]; vendor demo writes REG_45 right after REG_44 for TX 300 Hz [S0086 src/bk_driver.c#L524-L525].

## Notes

- No separate semantics are given by the vendor; always write REG_44 then REG_45 as a pair [S0086 src/bk_driver.c#L524-L525] SINGLE.

See also (source conflicts): [C024](../../conflicts.md#c024) AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55).
