---
reg: 0x42
chip: bk4829
name: Demodulator profile (FM/AM)
access: unknown
reset: 0x6B5A
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_42: Demodulator profile (FM/AM)

Not described by the vendor; reset 0x6B5A [S0486 p.38]. Every examined firmware writes a pair of values at every demodulator change: 0x6B5A for FM and 0x6F5C for AM [S0046 openocd/fw_annotated.c#L19032], [S0046 openocd/fw_annotated.c#L19122], [S0095 v7/board/bk4829.c#L319], [S0084 drivers/bk4829/src/lib.rs#L637], [S0129 src/drivers/bk48x9/bk4829.c#L157]. Written together with REG_2A (0x7400 FM / 0x7434 AM), REG_31 bit 0 and REG_2B.

BK4819 equivalent: differs (see below) ([REG_42](../../bk4819/registers/REG_42.md)). Reset value only; the BK4819 manual lists 0x6B5C, i.e. the FM value differs by 2 [S0466 p.25]. Reset differs: BK4829 0x6B5A [S0486 p.38] vs BK4819 0x6B5C [S0466 p.25].

Reset value (whole word): 0x6B5A [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | DEMOD_PROFILE | RW | 0x6B5A | FM = 0x6B5A, AM = 0x6F5C (written together with REG_2A and REG_31 bit 0) | MULTI | [S0046 openocd/fw_annotated.c#L19032], [S0046 openocd/fw_annotated.c#L19122], [S0095 v7/board/bk4829.c#L319] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6B5A | `RADIO_SetModulation`, `bk4829_scrambler_disable`, `set_demodulator` | MULTI | [S0005 App/radio.c#L1179], [S0046 openocd/fw_annotated.c#L19122], [S0096 src/drivers/bk4829.c#L771], [S0095 v7/board/bk4829.c#L312] |
| 0x6F5C | `RADIO_SetModulation`, `bk4829_scrambler_enable`, `set_demodulator` | MULTI | [S0005 App/radio.c#L1160], [S0046 openocd/fw_annotated.c#L19032], [S0096 src/drivers/bk4829.c#L760], [S0095 v7/board/bk4829.c#L319] |

## Notes

- The sequence for AM: REG_31 bit 0 = 1, REG_42 = 0x6F5C, REG_2A = 0x7434, then REG_2B/REG_2F/REG_54/REG_55; for FM: REG_31 bit 0 = 0, REG_42 = 0x6B5A, REG_2A = 0x7400, REG_2B = 0, REG_2F = 0x9890 [S0005 App/radio.c#L1159-L1182]. MULTI (also [S0084 drivers/bk4829/src/lib.rs#L631-L639])
- The vendor table does not describe REG_42 or REG_2A as demodulator controls: [S0084 drivers/bk4829/src/lib.rs#L629] states "REG_42 and REG_2A are undocumented". SINGLE

See also (source conflicts): [C062](../../conflicts.md#c062) Scrambler register recipe on RT-950 Pro (S0096).
