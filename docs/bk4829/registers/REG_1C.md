---
reg: 0x1C
chip: bk4829
name: Undocumented tuning register 1C
access: unknown
reset: 0x0000
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_1C: Undocumented tuning register 1C

Not described by the vendor; reset 0x0000 [S0486 p.39]. Written once at start-up with 0x07C0 by K1 and RT-950 Pro firmware [S0005 App/driver/bk4829.c#L177], [S0046 openocd/fw_annotated.c#L19419], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L201]; one RT-950 Pro driver lists 0x0F80 instead [S0096 src/drivers/bk4829.c#L200].

BK4819 equivalent: same. Reset value only (0x0000 on both chips) [S0466 p.26].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | UNDOC_1C | RW | 0x0000 | Firmware start-up value 0x07C0 (RT-950 Pro driver S0096 lists 0x0F80) | MULTI | [S0005 App/driver/bk4829.c#L177], [S0046 openocd/fw_annotated.c#L19419], [S0084 drivers/bk4829/src/lib.rs#L124] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x07C0 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L177], [S0046 openocd/fw_annotated.c#L19419], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L201] |
| 0x0F80 | start-up init table | SINGLE | [S0096 src/drivers/bk4829.c#L200] |
| 0x01C0 | IF-mode helper (zero-IF and LPF modes), commented "for 55nm" | SINGLE | [S0077 src/driver/bk4829.c#L573], [S0077 src/driver/bk4829.c#L578] |
| 0x0122 | same helper, band-pass (BPF) mode | SINGLE | [S0077 src/driver/bk4829.c#L583] |

## Notes

- The S0096 value 0x0F80 contradicts S0084, S0046, S0095 and S0005 (0x07C0); S0096 also gives an incorrect label ("AF gain DAC") to the register. CONFLICT (see [C058](../../conflicts.md#c058), topic "RT-950 init tables")
- fagci k1-scaner pairs REG_1C with REG_1D to select the IF filter shape: zero IF = (0x01C0, 0x0000), LPF = (0x01C0, 0xE555), BPF = (0x0122, 0x2AAB). The start-up value 0x07C0 is written later in its init. Meaning of the fields is not documented; the pairing is the only evidence. [S0077 src/driver/bk4829.c#L570-L586] INFER
