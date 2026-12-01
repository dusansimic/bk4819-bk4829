---
reg: 0x0D
chip: bk4819
name: Frequency scan result (high part) and busy flag
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0D: Frequency scan result, high bits and busy flag

Read-only. Together with [REG_0E](REG_0E.md) it returns the frequency counted by the on-chip frequency scanner (enabled via [REG_32](REG_32.md)): `freq_10Hz = ((REG_0D & 0x7FF) << 16) + REG_0E`. [S0466 p.6] [S0463 p.37]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | SCAN_BUSY | R | - | 1 = busy, 0 = finished | DS | [S0466 p.6], [S0463 p.37] |
| 10:0 | FREQ_HI | R | - | upper bits of the 10 Hz-unit frequency (vendor text says "high 16 bits"; only 11 bits exist) | DS | [S0466 p.6] |
| 14:11 | (undocumented) | R | - | not described | DS | [S0466 p.6] |

## Values used in practice

| Procedure | Conf. | Sources |
|---|---|---|
| poll until bit 15 = 0, then read REG_0E; result = ((REG_0D & 0x7FF) << 16) \| REG_0E in 10 Hz units | MULTI | [S0001 driver/bk4819.c#L746-L759], [S0086 src/bk_scan.c#L19-L45], [S0070 docs/bk4819.md#L239-L240], [S0235 nicfw/scan/scan.c#L366-L372] |
| scan runs for ~200 ms before polling (Beken reference), polled every 10 ms for up to ~2 s | SINGLE | [S0086 src/bk_scan.c#L21-L33] |

## Notes

- Feeding the chip needs a signal larger than about -40 dBm on LNAIN. [S0463 p.37] DS
- Result frequency may be a harmonic of the true signal; stock RT-470X firmware folds harmonics in software. [S0070 docs/bk4819.md#L239-L242] SINGLE
- The Beken reference code ignores the busy-return value and judges success from the frequency (a Chinese comment says the value is not reliable). [S0086 src/bk_scan.c#L18]
