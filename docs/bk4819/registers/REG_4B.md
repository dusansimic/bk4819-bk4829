---
reg: 0x4B
chip: bk4819
name: AF level controller (ALC) disable
access: RW
reset: 0x7100
documented_by_vendor: true
---

# REG_4B: ALC disable

Bit 5 disables the AF level controller (ALC) in the TX audio path. Reset 0x7100 (bit 5 = 0, ALC enabled) [S0466 p.18][S0466 p.25] DS. The vendor says ALC must be disabled (with MIC AGC, REG_19<15> = 1) in DMR/digital applications [S0463 p.27] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 5 | ALC_DISABLE | RW | 0 | 1 = disable AF level controller, 0 = enable | DS | [S0466 p.18], [S0463 p.27] |
| 15:6, 4:0 | (undocumented) | RW | 0x1C4 / 0 | Reset 0x7100 has bits 14:12 = 111 and bit 8 = 1; stock writes 0x7102 | SINGLE | [S0466 p.25], [S0070 docs/bk4819-regwrites.md#L187] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x7102 | Stock init (RT-470X, C62, RT-890 OEFW): "enable TX audio AGC" in the K5 lineage | MULTI | [S0070 docs/core-reference.md#L254], [S0211 reconstructed/radio/bk4819.c#L154], [S0225 driver/bk4819.c#L226], [S0002 driver/bk4819.c#L1097] |
| 0x7120 | OneOfEleven "disable TX audio AGC" variant (0x7102 with bit 5 set, bit 1 cleared) | SINGLE | [S0002 driver/bk4819.c#L1102], [S0211 reconstructed/radio/bk4819.c#L158] |
| reg \| (1<<5) | AM TX: set bit 5 to disable ALC alongside TX filter bypass | SINGLE | [S0052 functions.c#L213-L214] |
| reg & ~(1<<5) | Restore ALC after AM TX | SINGLE | [S0052 radio.c#L1062-L1063] |

## Notes

- BK4829 moves the ALC disable bit to REG_7D<6> [S0486 p.27][S0486 p.37] DS; REG_4B is not in the BK4829 field table, and Ferrite notes "REG_4B[5] is the older chip's place for it" [S0084 crates/ferrite-radio/src/chip.rs#L618] SINGLE.
- REG_4B reset differs on BK4829 (0x710D) [S0486 p.38] DS.
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_4B = 0x7102 next to the post-reset value 0x7100; only bit 1 differs from the reset value; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)

See also (source conflicts): [C055](../../conflicts.md#c055) ALC disable location (REG_7D<6> vs REG_4B<5>).
