---
reg: 0x29
chip: bk4829
name: TX DC filter (HPF1)
access: RW
reset: 0xA600
documented_by_vendor: true
---

# REG_29: TX DC filter (HPF1)

Bits 11:9 select the transmit DC-removal filter (HPF1; 000 bypasses it) [S0486 p.10]. Reset 0xA600 [S0486 p.38].

BK4819 equivalent: differs (see below) ([REG_29](../../bk4819/registers/REG_29.md)). BK4819 REG_29 holds the AF TX compressor ratio and points [S0466 p.8]; BK4829 REG_29 is the TX DC filter bandwidth. Reset differs: BK4829 0xA600 [S0486 p.38] vs BK4819 0xAB40 [S0466 p.25].

Reset value (whole word): 0xA600 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:9 | TX_DC_FILTER_BW | RW | 0b011 | Tx DCC Filter(HPF1) 000=Bypass DC filter; | DS | [S0486 p.10] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xAA00 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L188], [S0046 openocd/fw_annotated.c#L19428], [S0096 src/drivers/bk4829.c#L210], [S0084 drivers/bk4829/src/lib.rs#L125], [S0095 v7/board/bk4829.c#L203] |

## Notes

- Start-up value in K1 stock and RT-950 Pro stock is 0xAA00 (HPF1 = 101b) [S0005 App/driver/bk4829.c#L188], [S0046 openocd/fw_annotated.c#L19428], [S0096 src/drivers/bk4829.c#L210]. MULTI
- The BK4829 firmware derivative note: this register contains TX HPF1 settings, not compressor ratios [S0274 App/driver/bk4829.c#L936-L941]. SINGLE

See also (source conflicts): [C065](../../conflicts.md#c065) REG_28 / REG_29 meaning on BK4829.
