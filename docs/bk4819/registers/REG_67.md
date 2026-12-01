---
reg: 0x67
chip: bk4819
name: RSSI
access: R
reset: unknown
documented_by_vendor: true
---

# REG_67: RSSI

Read-only received signal strength, 0.5 dB per step: RSSI (dBm) = REG_67<8:0> / 2 - 160 [S0466 p.22][S0463 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 8:0 | RSSI | R | - | 0.5 dB/step; dBm = value/2 - 160 | DS | [S0466 p.22] |

## Formulas

`rssi_dBm = (REG_67 & 0x1FF) / 2 - 160` [S0466 p.22] DS. Firmware masks with 0x01FF [S0001 driver/bk4819.c#L743], [S0003 driver/bk4819.c#L1454] MULTI.

## Notes

- Stock RT-470X reads RSSI directly and a "half" variant [S0070 docs/bk4819-regwrites.md#L243-L246] SINGLE.
- Squelch thresholds are in REG_78 (same units). RSSI-table registers: [REG_7B](REG_7B.md), [REG_7C](REG_7C.md). Settling and AGC interplay: see the RSSI feature page.

See also (source conflicts): [C042](../../conflicts.md#c042) RSSI to dBm offset.
