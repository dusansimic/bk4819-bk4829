---
reg: 0x50
chip: bk4829
name: AF TX mute
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_50: AF TX mute

Bit 15 mutes the AF transmit path (1 = mute), used for DTMF transmit and similar [S0486 p.27]. Reset 0x0000 [S0486 p.39]. Firmware writes the whole word as 0xBB18 (mute) and 0x3B18 (unmute): bits 14:0 hold 0x3B18, not described by the vendor [S0005 App/driver/bk4829.c#L1067], [S0005 App/driver/bk4829.c#L1072], [S0046 openocd/fw_annotated.c#L18462], [S0046 openocd/fw_annotated.c#L18445], [S0095 v7/board/bk4829.c#L488].

BK4819 equivalent: differs (see below) ([REG_50](../../bk4819/registers/REG_50.md)). Same mute bit; reset differs (BK4819 0x3B20, i.e. the 0x3B.. pattern is already in the BK4819 reset value, BK4829 resets to 0x0000) [S0466 p.18]. Reset differs: BK4829 0x0000 [S0486 p.39] vs BK4819 0x3B20 [S0466 p.25].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | AF_TX_MUTE | RW | 0 | Enable AF Tx Mute (for DTMF Tx or other applications). 1=Mute; 0=Normal | DS | [S0486 p.27] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3B18 | `BK4819_ExitTxMute`, `BK48X9_StartTxTail`, `apply_demod_af` (+2 more) | MULTI | [S0005 App/driver/bk4829.c#L1072], [S0046 openocd/fw_annotated.c#L18445], [S0170 src/drivers/src/bk4829.rs#L186], [S0095 v7/board/bk4829.c#L488] |
| 0xBB18 | `BK4819_EnterTxMute`, `BK48X9_StartTxTail`, `apply_demod_af` (+5 more) | MULTI | [S0005 App/driver/bk4829.c#L1067], [S0046 openocd/fw_annotated.c#L18462], [S0170 src/drivers/src/bk4829.rs#L189], [S0095 v7/board/bk4829.c#L476] |

## Notes

- The 0x3B18 pattern is written at every key-up on RT-950 Pro stock V0.29 and reads back as 0 [S0083 manual/15-transmitting.md#L159]. SINGLE
- A kernel driver names the same two values for TxMute/ExitTxMute [S0170 src/drivers/src/bk4829/registers.rs#L47]. SINGLE
- On a mute the RT-950 Pro tone generator keeps the 0xBB18 value while a tone is set up to avoid a click [S0095 v7/board/bk4829.c#L426]. SINGLE

