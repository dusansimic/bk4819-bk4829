---
reg: 0x2C
chip: bk4829
name: Pre-emphasis gain and DRC
access: RW
reset: 0x3462
documented_by_vendor: true
---

# REG_2C: Pre-emphasis gain and DRC

Bits 14:12 set the AF amplitude-detect frame length (after pre/de-emphasis): 000 = 0 ms, 001 = 4 ms, 010 = 8 ms, 011 = 16 ms ... 111 = 28 ms; bits 11:6 are the pre/de-emphasis DRC time constant (release bits 11:9, attack bits 8:6, 000 = 0 ms, 001 = 6 ms ... 111 = 384 ms); bits 5:0 are the pre-emphasis gain in dB (24 = 0 dB, 25 = 1 dB, 34 = 10 dB) [S0486 p.12-13]. Reset 0x3462 [S0486 p.38].

BK4819 equivalent: no equivalent ([REG_2C](../../bk4819/registers/REG_2C.md)). Not documented in the BK4819 register manual (S0466 lists only a reset value, 0x5B05). Reset differs: BK4829 0x3462 [S0486 p.38] vs BK4819 0x5B05 [S0466 p.25].

Reset value (whole word): 0x3462 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:12 | AF_AMP_DETECTION_FRAME_LEN | RW | 0b011 | AF Amplitude Detection Frame Length,(after Pre/De- emphasis) 000=0 ms 001=4 ms 010= 8ms 011=16 ms … 111=28 ms | DS | [S0486 p.12] |
| 11:6 | PRE_DE_EMPHASIS_DRC_TIME | RW | 0b010001 | Pre/De-emphasis DRC Time Constant. <5:3>for Release Time. <2:0>for Attack Time. 000=0 ms 001=6 ms 010=12ms 011=24 ms 100=48 ms 101=96 ms 110=192 ms 111=384 ms | DS | [S0486 p.12] |
| 5:0 | PRE_EMPHASIS_GAIN | RW | 0x22 (34) | Pre-emhpasis Gain(dB) 24=0dB 25=1dB 34=10dB | DS | [S0486 p.13] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x1822 | `BK4819_Init`, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L190], [S0046 openocd/fw_annotated.c#L19430], [S0095 v7/board/bk4829.c#L203] |
| 0x0022 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L212], [S0084 drivers/bk4829/src/lib.rs#L126] |
| 0x6662 | k1-scaner FM-only value ("emphasis/TX gain"), restored to 0x1822 for other modulations | SINGLE | [S0077 src/driver/bk4829.c#L657], [S0077 src/driver/bk4829.c#L662] |

## Notes

- Start-up writes 0x0022 (RT-950 Pro stock: gain field = 34 = 10 dB) or 0x1822 (K1 stock: also sets frame length 001b and DRC bits) [S0096 src/drivers/bk4829.c#L212], [S0084 drivers/bk4829/src/lib.rs#L126], [S0005 App/driver/bk4829.c#L190], [S0046 openocd/fw_annotated.c#L19430]. MULTI
- A firmware raises the gain field to 37, 39 or 42 (about 1 dB per count measured) for quiet microphones, restoring 0x0022 after transmit [S0083 manual/18-vox-mic.md#L52]. SINGLE

