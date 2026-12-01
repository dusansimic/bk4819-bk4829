---
reg: 0x34
chip: bk4829
name: GPIO0-3 output type select
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_34: GPIO0-3 output type select

Four 4-bit selectors choosing what each of GPIO3 (bits 15:12), GPIO2 (11:8), GPIO1 (7:4) and GPIO0 (3:0) outputs when its output is enabled in REG_33: 0 = fixed high/low level from REG_33, 1 = interrupt, 2 = squelch, 3 = VOX, 4 = CTCSS/CDCSS compare result, 5 = CTCSS compare result, 6 = CDCSS compare result, 7 = tail detected, 8 = DTMF/5-tone symbol received flag, 9 = CTCSS/CDCSS digital wave; others reserved [S0486 p.18]. Reset 0x0000 [S0486 p.39].

BK4819 equivalent: same ([REG_34](../../bk4819/registers/REG_34.md)). Identical definition [S0466 p.12].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | GPIO3_OUT_TYPE_SEL | RW | 0x0 | GPIO3 (PIN31) Output Type Selection. The Definitions is the same as REG_34<3:0>. | DS | [S0486 p.18] |
| 11:8 | GPIO2_OUT_TYPE_SEL | RW | 0x0 | GPIO2 (PIN32) Output Type Selection. The Definitions is the same as REG_34<3:0>. | DS | [S0486 p.18] |
| 7:4 | GPIO1_OUT_TYPE_SEL | RW | 0x0 | GPIO1 (PIN1) Output Type Selection. The Definitions is the same as REG_34<3:0>. | DS | [S0486 p.18] |
| 3:0 | GPIO0_OUT_TYPE_SEL | RW | 0x0 | GPIO0 (PIN2) Output Type Selection. 0=High/Low 1=Interrupt 2=Squelch 3=VoX 4=CTCSS/CDCSS Compared Result 5=CTCSS Compared Result 6=CDCSS Compared Result 7=Tail Detected Result 8=DTMF/5Tone Symbol Received Flag 9=CTCSS/CDCSS Digital Wave Others=Reserved | DS | [S0486 p.18] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- No examined implementation writes this register. SINGLE

**GPIO labels:** this page uses the V1.1/BK4829-datasheet pin labels (GPIO0 = PIN2 ... GPIO6 = PIN28). Conflict [C010](../../conflicts.md#c010) (GPIO numbering) applies to BK4829 as well as BK4819: the 2021 V3 list and stock firmware use the legacy labels (PIN28 = GPIO0 ... PIN2 = GPIO6), so legacy label n = 6 - n shown here; pin number and register bit position are identical under both labelings. [S0486 p.16-19] [S0471 p.7] DS

See also (source conflicts): [C010](../../conflicts.md#c010) GPIO numbering (pin to GPIOn label and register bits).
