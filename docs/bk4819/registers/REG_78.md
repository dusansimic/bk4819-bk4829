---
reg: 0x78
chip: bk4819
name: Squelch RSSI thresholds
access: RW
reset: 0x4846
documented_by_vendor: true
---

# REG_78: RSSI thresholds for squelch

Open (squelch = 1) and close (squelch = 0) RSSI thresholds in 0.5 dB steps. Reset 0x4846 [S0466 p.23][S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | RSSI_THR_OPEN | RW | 0x48 | RSSI threshold for squelch = 1 (open), 0.5 dB/step | DS | [S0466 p.23], [S0463 p.26] |
| 7:0 | RSSI_THR_CLOSE | RW | 0x46 | RSSI threshold for squelch = 0 (close), 0.5 dB/step | DS | [S0466 p.23] |

Units follow [REG_67](REG_67.md): `thr = 2*(dBm + 160)`.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (open<<8) \| close | Squelch set-up write | MULTI | [S0001 driver/bk4819.c#L334], [S0086 src/bk_driver.c#L39], [S0003 driver/bk4819.c#L770] |
| 0x4846 | Stock C62 "REG_78" and reset | SINGLE | [S0211 reconstructed/radio/bk4819.c#L392] |
| 0x4746 | Vendor demo defaults (open 0x47, close 0x46) | SINGLE | [S0086 inc/bk_include.h#L64-L65] |

## Notes

- Related: [REG_77](REG_77.md), [REG_4D](REG_4D.md), [REG_4F](REG_4F.md).
