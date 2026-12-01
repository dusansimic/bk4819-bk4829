---
reg: 0x55
chip: bk4819
name: RX 300 Hz AF response coefficient (part 2)
access: RW
reset: 0x31A9
documented_by_vendor: true
---

# REG_55: RX 300 Hz AF response coefficient 2

RX counterpart of [REG_45](REG_45.md); reset 0x31A9 [S0466 p.20][S0466 p.25] DS. Written together with [REG_54](REG_54.md).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RX_AF_300HZ_B | RW | 0x31A9 | 300 Hz AF response coefficient for RX | DS | [S0466 p.20] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x31A9 | Default pair partner of REG_54 = 0x9009 on BK4829 K1 firmware | MULTI | [S0005 App/radio.c#L122], [S0005 App/radio.c#L1167] |
| 0x3200 / 0x33A9 / 0x3600 / 0x3AF0 / 0x3D00 | K1 FM audio profile table | SINGLE | [S0005 App/radio.c#L78-L84] |

## Notes

- See [REG_54](REG_54.md) and [REG_44](REG_44.md).

See also (source conflicts): [C024](../../conflicts.md#c024) AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55).
