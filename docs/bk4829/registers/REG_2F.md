---
reg: 0x2F
chip: bk4829
name: De-emphasis gain and TX soft limiter
access: RW
reset: 0x98D8
documented_by_vendor: true
---

# REG_2F: De-emphasis gain and TX soft limiter

Bits 13:8 are the de-emphasis gain in dB (24 = 0 dB, 25 = 1 dB, 34 = 10 dB), bits 7:5 the TX soft-limiter factor (000 = bypass ... 111 = hard limit), bits 4:0 the soft-limiter threshold (0 = 0.5 ... 31 = 0.99) [S0486 p.13-14]. Reset 0x98D8 [S0486 p.39].

BK4819 equivalent: no equivalent ([REG_2F](../../bk4819/registers/REG_2F.md)). Not documented in the BK4819 register manual (S0466 lists only a reset value, 0xF49B). Reset differs: BK4829 0x98D8 [S0486 p.39] vs BK4819 0xF49B [S0466 p.25].

Reset value (whole word): 0x98D8 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13:8 | DE_EMPHASIS_GAIN | RW | 0x18 (24) | De-emhpasis Gain(dB) 24=0dB 25=1dB 34=10dB | DS | [S0486 p.13] |
| 7:5 | TX_SOFT_LIMITER_FACTOR | RW | 0b110 | Tx Soft Limiter Factor 000=bypass … 111=hard limit | DS | [S0486 p.14] |
| 4:0 | TX_SOFT_LIMITER_THR | RW | 0x18 (24) | Tx Soft Limiter Threshold 0=0.5 .. 31=0.99 | DS | [S0486 p.14] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9890 | `BK4819_Init`, `RADIO_SetModulation`, `BK48X9_ConfigureDemodulator` (+3 more) | MULTI | [S0005 App/driver/bk4829.c#L191], [S0046 openocd/fw_annotated.c#L19125], [S0096 src/drivers/bk4829.c#L213], [S0084 drivers/bk4829/src/lib.rs#L126], [S0095 v7/board/bk4829.c#L204] |
| 0x9990 | `set_demodulator` | MULTI | [S0046 openocd/fw_annotated.c#L19035], [S0095 v7/board/bk4829.c#L319] |

## Notes

- FM receive/start-up value 0x9890 (de-emphasis 0 dB, limiter factor 100b, threshold 16) and AM value 0x9990 (+1 dB) [S0005 App/driver/bk4829.c#L191], [S0046 openocd/fw_annotated.c#L19035], [S0046 openocd/fw_annotated.c#L19125], [S0096 src/drivers/bk4829.c#L213]. MULTI
- A test mode clears bits 7:5 to switch the TX soft limiter off [S0083 manual/37-terminal-cps.md#L131]. SINGLE

