---
reg: 0x36
chip: bk4829
name: PA bias and gain
access: RW
reset: 0x003F
documented_by_vendor: true
---

# REG_36: PA bias and gain

Bits 15:8 set the PA bias voltage on the PACTL pin (0x00 = 0 V ... 0xFF = 3.2 V), bit 7 enables the PACTL output (0 = pin forced to 0 V), bits 5:3 are PA Gain1 and bits 2:0 PA Gain2 (111 = maximum ... 000 = minimum) [S0486 p.19]. Reset 0x003F [S0486 p.39].

BK4819 equivalent: same ([REG_36](../../bk4819/registers/REG_36.md)). Identical definition [S0466 p.12-13].

Reset value (whole word): 0x003F [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | PA_BIAS_OUT | RW | 0 | PA Bias output 0~3.2V 0x00=0V … 0xFF=3.2V | DS | [S0486 p.19] |
| 7 | PACTL_OUT_EN | RW | 0 | 1=Enable PACTL output; 0=Disable(Output 0 V) | DS | [S0486 p.19] |
| 5:3 | PA_GAIN1_TUNING | RW | 0b111 | PA Gain1 Tuning. 111(max)->000(min) | DS | [S0486 p.19] |
| 2:0 | PA_GAIN2_TUNING | RW | 0b111 | PA Gain2 Tuning. 111(max)->000(min) | DS | [S0486 p.19] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0022 | Start-up value: PA output off (bit 7 clear), Gain1 = 4, Gain2 = 2 | MULTI | [S0005 App/driver/bk4829.c#L110], [S0046 openocd/fw_annotated.c#L19392], [S0095 v7/board/bk4829.c#L196] |
| (bias << 8) + 0x80 + gain | Transmit: bias byte from the calibration for the power level, PA enable set, gain field 0x08 below 280 MHz and 0x22 (34) at or above 280 MHz | MULTI | [S0046 openocd/fw_annotated.c#L19615], [S0005 App/driver/bk4829.c#L751], [S0084 drivers/bk4829/src/tx.rs#L89] |
| 0x0000 | PA off (PACTL 0 V) while only tones are played | MULTI | [S0005 App/driver/bk4829.c#L751], [S0129 src/drivers/bk48x9/bk4829.c#L108] |

## Notes

- At unkey the PA control bit 7 is cleared first (read-modify-write), then REG_30 is set to 0 [S0084 drivers/bk4829/src/tx.rs#L81-L84]. SINGLE
- The stock threshold for the gain field is 280 MHz (stored as 28 000 000 in 10 Hz units) [S0046 openocd/fw_annotated.c#L1931], [S0046 openocd/fw_annotated.c#L19615]. SINGLE
- Before driving the PA a firmware reads REG_36 (with REG_38/39, REG_30, REG_3B) back and compares [S0083 manual/15-transmitting.md#L67]. SINGLE

