---
reg: 0x49
chip: bk4829
name: RF AGC thresholds and LO selection
access: RW
reset: 0x2830
documented_by_vendor: true
---

# REG_49: RF AGC thresholds and LO selection

Bits 15:14 select the local-oscillator mode (0x = automatic high/low LO, 10 = force low LO, 11 = force high LO), bits 13:7 the RF AGC high threshold and bits 6:0 the RF AGC low threshold, one dB per LSB [S0486 p.27]. Reset 0x2830 (thresholds 0x50 and 0x30) [S0486 p.38]. All examined firmware writes 0x2AB2 (high 0x55 = 85, low 0x32 = 50, automatic LO) at start-up [S0005 App/driver/bk4829.c#L119], [S0046 openocd/fw_annotated.c#L19398], [S0096 src/drivers/bk4829.c#L198], [S0084 drivers/bk4829/src/lib.rs#L124].

BK4819 equivalent: same ([REG_49](../../bk4819/registers/REG_49.md)). Identical definition and reset value [S0466 p.18].

Reset value (whole word): 0x2830 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:14 | LO_SELECT | RW | 0b00 | High/Low Lo Selection. 0X=Auto High/Low Lo; 10=Low Lo; 11=High Lo. | DS | [S0486 p.27] |
| 13:7 | RF_AGC_HIGH_THR | RW | 0x50 | RF AGC High Threshold. LSB->1dB | DS | [S0486 p.27] |
| 6:0 | RF_AGC_LOW_THR | RW | 0x30 | RF AGC Low Threshold. LSB->1dB | DS | [S0486 p.27] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x2AB2 | `BK4819_Init`, `BK4819_InitAGC`, `BK48X9_SetAGC` (+2 more) | MULTI | [S0005 App/driver/bk4829.c#L119], [S0046 openocd/fw_annotated.c#L19398], [S0096 src/drivers/bk4829.c#L198], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L197] |

## Notes

- Decode of 0x2AB2 is our arithmetic: 0x2AB2 = 0010 1010 1011 0010, so bits 15:14 = 00, bits 13:7 = 0x55 = 85 and bits 6:0 = 0x32 = 50. INFER
- Older K1 derivative code wrote (50 << 7 | 32) for AM and (84 << 7 | 56) for FM [S0538 src/drivers/bsp/bk4829.c#L398-L402]. SINGLE
- A kernel driver rewrites REG_49 as the AGC target/speed [S0170 src/drivers/src/bk4829.rs#L1344], [S0170 src/drivers/src/bk4829.rs#L1356]. SINGLE

