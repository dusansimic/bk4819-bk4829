---
reg: 0x39
chip: bk4829
name: Frequency word, high 16 bits
access: RW
reset: 0x0271
documented_by_vendor: true
---

# REG_39: Frequency word, high 16 bits

High half of the RF frequency word, see REG_38 ([REG_38](REG_38.md)). Reset 0x0271 [S0486 p.39]. Practical range: the datasheet gives 18-580 MHz and 760-1160 MHz (see [S0430]).

BK4819 equivalent: same ([REG_39](../../bk4819/registers/REG_39.md)). Identical definition and reset value [S0466 p.14].

Reset value (whole word): 0x0271 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_HI | RW | 0x0271 | Frequency word, high 16 bits (the frequency is (REG_39 << 16 + REG_38) x 10 Hz) | DS | [S0486 p.21] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Bits 15:11 are zero for any frequency below about 2.1 GHz. INFER (arithmetic on the word format)
- One discussion measured the minimum detectable signal at 1000 MHz (-102 dBm) and 1160 MHz (-77 dBm) with nothing at 1225 MHz [S0430]. SINGLE

See also (source conflicts): [C003](../../conflicts.md#c003) Frequency word units on BK4829.
