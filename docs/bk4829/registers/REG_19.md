---
reg: 0x19
chip: bk4829
name: MIC AGC control
access: RW
reset: 0x9041
documented_by_vendor: true
---

# REG_19: MIC AGC control

Bit 15 disables the automatic microphone PGA gain control (1 = disabled, 0 = enabled) [S0486 p.10]. K1 and RT-950 Pro stock firmware leave the MIC AGC enabled (written value 0x1041, bit 15 clear) [S0046 openocd/fw_annotated.c#L19426], [S0096 src/drivers/bk4829.c#L208]; data-mode firmware sets bit 15 to switch the AGC off for AFSK/FSK transmit [S0083 manual/25-aprs.md#L119].

BK4819 equivalent: same ([REG_19](../../bk4819/registers/REG_19.md)). Identical definition and reset value 0x9041 [S0466 p.7].

Reset value (whole word): 0x9041 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | MIC_AGC_DISABLE | RW | 1 | Automatic MIC PGA Gain Controller (MIC AGC) Disable. 1=Disable; 0=Enable. | DS | [S0486 p.10] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x1041 | `BK4819_Init`, `BK48X9_ExitBypass`, start-up init table (+1 more) | MULTI | [S0005 App/driver/bk4829.c#L186], [S0046 openocd/fw_annotated.c#L19426], [S0096 src/drivers/bk4829.c#L208], [S0084 drivers/bk4829/src/lib.rs#L125], [S0095 v7/board/bk4829.c#L202] |
| 0x104E | `BK4819_Init` | SINGLE | [S0538 src/drivers/bsp/bk4829.c#L182] |

## Notes

- A K1 derivative exposes a MIC-AGC setting that rewrites the low bits (init value 0x104E) [S0538 src/drivers/bsp/bk4829.c#L182], [S0538 src/drivers/bsp/bk4829.c#L348]. SINGLE
- Bits 14:0 are not described by the vendor; the written value 0x1041 differs from the reset value 0x9041 only in bit 15. INFER (comparison of [S0486 p.10] and [S0486 p.39])

