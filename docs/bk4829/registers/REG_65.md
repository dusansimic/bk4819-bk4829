---
reg: 0x65
chip: bk4829
name: Ex-noise indicator
access: R
reset: unknown
documented_by_vendor: true
---

# REG_65: Ex-noise indicator

Read-only: bits 6:0 give the out-of-band noise (above 10 kHz) in dB per step, used for noise squelch [S0486 p.33]. Compared with the REG_4F thresholds.

BK4819 equivalent: same ([REG_65](../../bk4819/registers/REG_65.md)). Identical definition [S0466 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6:0 | EX_NOISE | R | - | Ex-noise indicator, dB/step. >10kHz AF | DS | [S0486 p.33] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Read in a software-squelch implementation together with REG_67 [S0083 manual/12-squelch.md#L70], [S0005 App/driver/bk4829.c#L1524]. SINGLE

