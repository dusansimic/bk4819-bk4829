---
reg: 0x53
chip: bk4819
name: Undocumented (stock init 0xE678)
access: RW
reset: 0xE66C
documented_by_vendor: false
---

# REG_53: Undocumented (TX audio level-control related)

No BK4819 field table exists; reset is 0xE66C [S0466 p.25] DS. Stock firmware writes 0xE678 at init; the K5 lineage comment calls it "???" [S0002 driver/bk4819.c#L134]. On BK4829 the register is documented as ALC time constants [S0486 p.29-30] DS, which suggests the BK4819 register has the same role (INFER).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0xE66C | BK4829: <13:0> ALC time constant (<5:3> release time, <2:0> attack time: 000=0 ms, 001=6, 010=12, 011=24, 100=48, 101=96, 110=192, 111=384 ms), <4:2> ALC amplitude-detection frame length (000=0 ms, 001=2, 010=4, ..., 100=14 ms) as documented for BK4829; the two bit ranges overlap in the source | INFER | [S0486 p.29-30] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xE678 | Stock init (RT-470X, C62, RT-890 OEFW); also OneOfEleven "TX audio mode 1" | MULTI | [S0070 docs/core-reference.md#L252], [S0211 reconstructed/radio/bk4819.c#L153], [S0225 driver/bk4819.c#L224], [S0002 driver/bk4819.c#L134] |
| 0x2028 | BK4829 init write (K1 / K5-V3) commented "audio ALC time constants" | MULTI | [S0005 App/driver/bk4829.c#L192], [S0076 src/driver/bk4829.c#L385] |
| 59000 (= 0xE678) | Same value in decimal in the C62 stock reconstruction | SINGLE | [S0211 reconstructed/radio/bk4819.c#L187] |

## Notes

- The BK4829 table gives default 0x1130 and field layout 13:0 [S0486 p.39]; BK4819 firmware values (0xE678) have bits 15:14 set, so the layout probably differs (INFER).
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_53 = 0xE678 next to the post-reset value 0xE66C; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
