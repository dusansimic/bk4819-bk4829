---
reg: 0x65
chip: bk4819
name: Ex-noise indicator
access: R
reset: unknown
documented_by_vendor: true
---

# REG_65: Ex-noise indicator

Read-only noise indicator measured outside the audio band; the squelch compares it against REG_4F thresholds. BK4829 table: "ex-noise indicator, dB/step, above 10 kHz AF" [S0466 p.22][S0486 p.33] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6:0 | EX_NOISE | R | - | Ex-noise indicator, dB per step | DS | [S0466 p.22], [S0463 p.26] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| Read mask | `REG_65 & 0x7F` | MULTI | [S0003 driver/bk4819.c#L1464], [S0001 app/uart.c#L318], [S0070 docs/bk4819-regwrites.md#L240] |

## Notes

- Related: [REG_4F](REG_4F.md), [REG_63](REG_63.md), [REG_67](REG_67.md).
