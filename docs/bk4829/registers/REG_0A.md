---
reg: 0x0A
chip: bk4829
name: GPIO input levels
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0A: GPIO input levels

Read-only: one bit per BK4829 GPIO pin (bits 6:0 = GPIO6..GPIO0), 1 = high [S0486 p.6]. GPIO0..GPIO6 are pins 2, 1, 32, 31, 30, 29, 28 [S0486 p.6].

BK4819 equivalent: same ([REG_0A](../../bk4819/registers/REG_0A.md)). Identical definition except that the BK4819 text gives no pin numbers [S0466 p.5].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6 | GPIO6_IN_IND | R | - | GPIO6 (PIN28) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |
| 5 | GPIO5_IN_IND | R | - | GPIO5 (PIN29) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |
| 4 | GPIO4_IN_IND | R | - | GPIO4 (PIN30) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |
| 3 | GPIO3_IN_IND | R | - | GPIO3 (PIN31) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |
| 2 | GPIO2_IN_IND | R | - | GPIO2 (PIN32) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |
| 1 | GPIO1_IN_IND | R | - | GPIO1 (PIN1) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |
| 0 | GPIO0_IN_IND | R | - | GPIO0 (PIN2) Input Indicator. 1=High; 0=Low. | DS | [S0486 p.6] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- No examined implementation reads this register. SINGLE

**GPIO labels:** this page uses the V1.1/BK4829-datasheet pin labels (GPIO0 = PIN2 ... GPIO6 = PIN28). Conflict [C010](../../conflicts.md#c010) (GPIO numbering) applies to BK4829 as well as BK4819: the 2021 V3 list and stock firmware use the legacy labels (PIN28 = GPIO0 ... PIN2 = GPIO6), so legacy label n = 6 - n shown here; pin number and register bit position are identical under both labelings. [S0486 p.16-19] [S0471 p.7] DS

See also (source conflicts): [C010](../../conflicts.md#c010) GPIO numbering (pin to GPIOn label and register bits).
