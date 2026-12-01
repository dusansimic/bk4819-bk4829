---
reg: 0x28
chip: bk4829
name: RX AF noise gate and HPF1 (DC filter)
access: RW
reset: 0x0A00
documented_by_vendor: true
---

# REG_28: RX AF noise gate and HPF1 (DC filter)

Bits 11:9 select the receive DC-removal filter (HPF1; 000 bypasses it), bit 8 enables the receive AF noise gate, bits 7:0 set the noise-gate level [S0486 p.10]. Reset 0x0A00 [S0486 p.38]. The BK4819 expander/compressor fields do not exist here: compander enable is REG_31 bit 3 instead [S0274 App/driver/bk4829.c#L936-L941].

BK4819 equivalent: differs (see below) ([REG_28](../../bk4819/registers/REG_28.md)). BK4819 REG_28 holds the AF RX expander ratio and points (bits 15:14, 13:7, 6:0) [S0466 p.8]; BK4829 REG_28 is a noise gate plus DC filter. Writing BK4819 compander tables here can mute audio [S0274 App/driver/bk4829.c#L936-L941]. Reset differs: BK4829 0x0A00 [S0486 p.38] vs BK4819 0x6B38 [S0466 p.25].

Reset value (whole word): 0x0A00 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:9 | RX_DC_FILTER_BW | RW | 0b101 | Rx DCC Filter(HPF1) 000=Bypass DC filter; | DS | [S0486 p.10] |
| 8 | RX_AF_NOISE_GATE_EN | RW | 0 | Rx AF Noise Gate Enable. | DS | [S0486 p.10] |
| 7:0 | RX_AF_NOISE_GATE_LEVEL | RW | 0 | Rx AF Noise Gate Level | DS | [S0486 p.10] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0B40 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L187], [S0046 openocd/fw_annotated.c#L19427], [S0096 src/drivers/bk4829.c#L209], [S0084 drivers/bk4829/src/lib.rs#L125], [S0095 v7/board/bk4829.c#L203] |
| 0x0600 | k1-scaner FM-only value ("noise gate"), restored to 0x0B40 for other modulations | SINGLE | [S0077 src/driver/bk4829.c#L656], [S0077 src/driver/bk4829.c#L661] |

## Notes

- Start-up value in K1 stock and RT-950 Pro stock is 0x0B40 (HPF1 = 101b, noise gate enabled, level 0x40) [S0005 App/driver/bk4829.c#L187], [S0046 openocd/fw_annotated.c#L19427], [S0096 src/drivers/bk4829.c#L209], [S0084 drivers/bk4829/src/lib.rs#L125]. MULTI
- K1 firmware toggles bit 8 at run time (read-modify-write) to follow its "RX gate" setting and when the RX compander is on [S0005 App/radio.c#L1203]. SINGLE
- A related firmware turns the receive noise gate (bit 8) on for the APRS slot [S0083 manual/12-squelch.md#L86]. SINGLE

See also (source conflicts): [C065](../../conflicts.md#c065) REG_28 / REG_29 meaning on BK4829.
