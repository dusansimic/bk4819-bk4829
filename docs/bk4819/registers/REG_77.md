---
reg: 0x77
chip: bk4819
name: Squelch mode select
access: RW
reset: 0xA8FF
documented_by_vendor: true
---

# REG_77: Squelch mode select

High byte chooses which indicators participate in the squelch decision. Reset 0xA8FF [S0466 p.23][S0466 p.25] DS. Present only in V1.1 and S0471, absent from S0454 [S0471 p.14].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | SQ_MODE | RW | 0xA8 | 0x88 or 0xA8 = RSSI + noise + glitch, 0xAA = RSSI + glitch, 0xCC = RSSI + noise, 0xFF = RSSI only | DS | [S0466 p.23] |
| 7:0 | (undocumented) | RW | 0xEF in firmware, reset 0xFF | Vendor lists default 0xEF for this byte in its field line but the default table says 0xFF | CONFLICT ([C054](../../conflicts.md#c054)) | [S0466 p.23], [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x88EF | RSSI + noise + glitch (RT-890 / stock RT-470X init, K1 BK4829 init) | MULTI | [S0070 docs/core-reference.md#L256], [S0211 reconstructed/radio/bk4819.c#L177], [S0005 App/driver/bk4829.c#L185] |
| 0xA8EF | Default RSSI + noise + glitch ("default") | SINGLE | [S0002 driver/bk4819.c#L100-L104] |
| 0xAAEF / 0xCCEF / 0xFFEF | RSSI+glitch / RSSI+noise / RSSI only | MULTI | [S0002 driver/bk4819.c#L102-L104], [S0268 driver/bk4819.c#L311-L317] |

## Notes

- OneOfEleven's source warns that altering REG_77 breaks the squelch [S0068 docs/research/04-hardware-matrix.md#L851] SINGLE.
- Related: [REG_78](REG_78.md), [REG_4D](REG_4D.md), [REG_4F](REG_4F.md).
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_77 = 0x88EF next to the post-reset value 0xA8FF; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
