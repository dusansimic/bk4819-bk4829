---
reg: 0x4F
chip: bk4829
name: Squelch noise thresholds
access: RW
reset: 0x2F2E
documented_by_vendor: true
---

# REG_4F: Squelch noise thresholds

Bits 14:8 = ex-noise threshold for squelch = 0 (close), bits 6:0 = ex-noise threshold for squelch = 1 (open) [S0486 p.27]. Reset 0x2F2E [S0486 p.39]. Firmware writes (close << 8) + open [S0005 App/driver/bk4829.c#L825], [S0129 src/drivers/bk48x9/bk4829.c#L67], [S0095 v7/board/bk4829.c#L809], [S0046 openocd/fw_annotated.c#L19504]. The read-back of REG_65 uses the same scale.

BK4819 equivalent: same ([REG_4F](../../bk4819/registers/REG_4F.md)). Identical definition and reset value [S0466 p.18].

Reset value (whole word): 0x2F2E [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:8 | NOISE_THR_CLOSE | RW | 0x2F | Ex-noise threshold for Squelch =0 | DS | [S0486 p.27] |
| 6:0 | NOISE_THR_OPEN | RW | 0x2E | Ex-noise threshold for Squelch =1 | DS | [S0486 p.27] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3F3B | RT-950 Pro stock start-up (close 0x3F, open 0x3B) | SINGLE | [S0096 src/drivers/bk4829.c#L223], [S0084 drivers/bk4829/src/lib.rs#L127] |
| 0x2322 | Fixed value for 26.020-26.110 MHz on the RT-950 Pro | SINGLE | [S0083 manual/12-squelch.md#L65] |

## Notes

- Noise squelch thresholds come from calibration per band: n for the band class and n minus a hysteresis for the close threshold [S0083 manual/12-squelch.md#L64]. SINGLE

