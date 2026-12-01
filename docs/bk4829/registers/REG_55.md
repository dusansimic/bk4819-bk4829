---
reg: 0x55
chip: bk4829
name: RX 300 Hz AF response coefficient (B)
access: RW
reset: 0x31A9
documented_by_vendor: true
---

# REG_55: RX 300 Hz AF response coefficient (B)

Second coefficient word of the 300 Hz AF response filter for the receive path [S0486 p.30]. Reset 0x31A9 [S0486 p.39]. RT-950 Pro stock writes 0x3040 [S0084 drivers/bk4829/src/lib.rs#L134]; see REG_54 ([REG_54](REG_54.md)) for the K1 profile pairs.

BK4819 equivalent: same ([REG_55](../../bk4819/registers/REG_55.md)). Identical definition and reset value [S0466 p.20].

Reset value (whole word): 0x31A9 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AF_RESP_300HZ_RX_B | RW | 0x31a9 | 300Hz AF Response coefficient for Rx. | DS | [S0486 p.30] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3040 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L244], [S0084 drivers/bk4829/src/lib.rs#L134] |
| 0x31A9 | `AUDIO_ApplyUSBProfile`, `RADIO_SetModulation`, `BK48X9_ConfigureDemodulator` | SINGLE | [S0005 App/radio.c#L122] |

## Notes

- The default pair (0x9009, 0x31A9) is restored for USB and generic FM [S0005 App/radio.c#L121-L122]. SINGLE

