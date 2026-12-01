---
reg: 0x54
chip: bk4819
name: RX 300 Hz AF response coefficient (part 1)
access: RW
reset: 0x9009
documented_by_vendor: true
---

# REG_54: RX 300 Hz AF response coefficient 1

RX counterpart of [REG_44](REG_44.md); reset 0x9009 [S0466 p.20][S0466 p.25] DS. Pair with [REG_55](REG_55.md). Same dB table as REG_44/45 (written to 0x54/0x55 for RX instead of 0x44/0x45) [S0086 src/bk_driver.c#L535-L541], [S0225 driver/bk4819.c#L272-L276].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RX_AF_300HZ_A | RW | 0x9009 | 300 Hz AF response coefficient for RX | DS | [S0466 p.20] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9009 | FM/USB/AM default write on BK4829 K1 / K5-V3 firmware (with REG_55 = 0x31A9) | MULTI | [S0005 App/radio.c#L121], [S0005 App/radio.c#L1166] |
| 0x9009 / 0x8546 / 0x8566 | K1 FM "audio profiles" FLAT/CLEAN/MID (0x9009), BOOST (0x8546), MAX (0x8566) paired with REG_55 = 0x3200/0x33A9/0x3600/0x3AF0/0x3D00 | SINGLE | [S0005 App/radio.c#L78-L84] |
| 0x8546 / 0x8566 | BK4829 firmware variants with REG_55 | SINGLE | [S0109 firmware-v3/App/radio.c#L82-L87] |
| 0x9009 / 0x8846 (AM profiles) | K1 AM profiles; the comments read the high byte (bits 14:8) as "narrow IF filter" and the low byte as IF gain | SINGLE | [S0005 App/radio.c#L97-L107] |

## Notes

- See [REG_44](REG_44.md) for the dB-indexed coefficient tables and the conflict about the "default" row.
- The K1 comments reinterpret REG_54/55 bit fields as IF filter shape and IF gain, which the vendor table does not describe: INFER, unverified [S0005 App/radio.c#L97-L107] SINGLE.

See also (source conflicts): [C024](../../conflicts.md#c024) AF response coefficients: 0 dB baseline (REG_44/45, REG_54/55).
