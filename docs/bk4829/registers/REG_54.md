---
reg: 0x54
chip: bk4829
name: RX 300 Hz AF response coefficient (A)
access: RW
reset: 0x9009
documented_by_vendor: true
---

# REG_54: RX 300 Hz AF response coefficient (A)

First coefficient word of the 300 Hz AF response filter for the receive path [S0486 p.30]. Reset 0x9009 [S0486 p.39]. K1 firmware uses it as an "IF profile" selector: FM profile table (REG_54 0x9009, 0x8546, 0x8566) and AM profiles (0x9009, 0x8846) [S0005 App/radio.c#L80-L84], [S0005 App/radio.c#L99-L107]; RT-950 Pro stock writes 0x91C1 [S0084 drivers/bk4829/src/lib.rs#L133], [S0096 src/drivers/bk4829.c#L243].

BK4819 equivalent: same ([REG_54](../../bk4819/registers/REG_54.md)). Identical definition and reset value [S0466 p.20].

Reset value (whole word): 0x9009 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AF_RESP_300HZ_RX_A | RW | 0x9009 | 300Hz AF Response coefficient for Rx. | DS | [S0486 p.30] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x91C1 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L243], [S0084 drivers/bk4829/src/lib.rs#L133] |
| 0x9009 | `AUDIO_ApplyUSBProfile`, `RADIO_SetModulation`, `BK48X9_ConfigureDemodulator` | SINGLE | [S0005 App/radio.c#L121] |

## Notes

- User-tested K1 FM profiles pair (REG_54, REG_55): FLAT 0x9009/0x3200, CLEAN 0x9009/0x33A9, MID 0x9009/0x3600, BOOST 0x8546/0x3AF0, MAX 0x8566/0x3D00; AM profiles 0x9009/0x31A9 and 0x8846/0x38C0 [S0005 App/radio.c#L80-L84], [S0005 App/radio.c#L99-L107], [S0431]. SINGLE
- The K1 firmware comments read REG_54[14:8] as IF filter width and REG_55[11:8] as IF gain; the vendor table gives only coefficient names. INFER

