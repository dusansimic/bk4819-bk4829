---
reg: 0x4F
chip: bk4819
name: Ex-noise squelch thresholds
access: RW
reset: 0x2F2E
documented_by_vendor: true
---

# REG_4F: Ex-noise thresholds for squelch

Two 7-bit thresholds on the "ex-noise" indicator (REG_65): squelch closes above the first, opens below the second. Reset 0x2F2E [S0466 p.18][S0466 p.25] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:8 | NOISE_THR_CLOSE | RW | 0x2F | Ex-noise threshold for squelch = 0 (close) | DS | [S0466 p.18], [S0463 p.26] |
| 6:0 | NOISE_THR_OPEN | RW | 0x2E | Ex-noise threshold for squelch = 1 (open) | DS | [S0466 p.18], [S0463 p.26] |
| 15, 7 | (undocumented) | RW | 0 | Unknown | SINGLE | [S0003 driver/bk4819.c#L752-L762] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (close<<8) \| open | Squelch set-up write | MULTI | [S0001 driver/bk4819.c#L333], [S0086 src/bk_driver.c#L38] |
| 0x3F3E | Stock RT-470X, RT-890 and C62 init (close 0x3F, open 0x3E), replaced per channel by the squelch set-up | MULTI | [S0070 docs/core-reference.md#L259], [S0211 reconstructed/radio/bk4819.c#L179] |
| 0x2E / 0x2F | Vendor demo defaults: open 0x2E (TH_NOISE_SQ_IN), close 0x2F (TH_NOISE_SQ_OUT) | SINGLE | [S0086 inc/bk_include.h#L66-L67] |

## Notes

- Noise indicator: [REG_65](REG_65.md). A higher number means more noise, so "open" threshold is below "close" (hysteresis) [S0466 p.22] INFER.
