---
reg: 0x78
chip: bk4829
name: Squelch RSSI thresholds
access: RW
reset: 0x4846
documented_by_vendor: true
---

# REG_78: Squelch RSSI thresholds

Bits 15:8 = RSSI threshold to open the squelch, bits 7:0 = threshold to close it, both in 0.5 dB steps on the REG_67 scale [S0486 p.36]. Reset 0x4846 [S0486 p.39]. Firmware writes (open << 8) + close [S0005 App/driver/bk4829.c#L833], [S0095 v7/board/bk4829.c#L810], [S0129 src/drivers/bk48x9/bk4829.c#L68], [S0046 openocd/fw_annotated.c#L19505].

BK4819 equivalent: same ([REG_78](../../bk4819/registers/REG_78.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0x4846 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | RSSI_THR_OPEN | RW | 0x48 | RSSI threshold for Squelch=1, 0.5dB/step | DS | [S0486 p.36] |
| 7:0 | RSSI_THR_CLOSE | RW | 0x46 | RSSI threshold for Squelch =0, 0.5dB/step | DS | [S0486 p.36] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | `bk4829_set_squelch` | SINGLE | [S0096 src/drivers/bk4829.c#L722] |

## Notes

- A level table from calibration gives the open and close bytes per squelch level; a band-dependent RSSI offset is subtracted [S0083 manual/12-squelch.md#L62]. SINGLE
- RT-950 Pro squelch-off writes REG_4D = 0xA000, REG_4E = 0x6F00, REG_4F = 0, REG_78 = 0 [S0096 src/drivers/bk4829.c#L719-L722]. SINGLE

