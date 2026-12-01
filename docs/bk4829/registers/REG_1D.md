---
reg: 0x1D
chip: bk4829
name: Undocumented tuning register 1D
access: unknown
reset: 0x2AAB
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_1D: Undocumented tuning register 1D

Not described by the vendor; reset 0x2AAB [S0486 p.39]. All examined firmware writes 0xE555 at start-up [S0005 App/driver/bk4829.c#L178], [S0046 openocd/fw_annotated.c#L19420], [S0096 src/drivers/bk4829.c#L201], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L201].

BK4819 equivalent: differs (see below). Reset value only; the BK4819 manual lists 0x0000 [S0466 p.26]. Reset differs: BK4829 0x2AAB [S0486 p.39] vs BK4819 0x0000 [S0466 p.26].

Reset value (whole word): 0x2AAB [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | UNDOC_1D | RW | 0x2AAB | Firmware start-up value 0xE555 | MULTI | [S0005 App/driver/bk4829.c#L178], [S0046 openocd/fw_annotated.c#L19420], [S0084 drivers/bk4829/src/lib.rs#L124] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xE555 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L178], [S0046 openocd/fw_annotated.c#L19420], [S0096 src/drivers/bk4829.c#L201], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L201] |
| 0x0000 | zero-IF mode with REG_1C = 0x01C0 | SINGLE | [S0077 src/driver/bk4829.c#L574] |
| 0x2AAB | band-pass mode with REG_1C = 0x0122 (same number as the BK4819 REG_3D reset, 8.46 kHz IF) | SINGLE | [S0077 src/driver/bk4829.c#L584] |
| 0x3555 / 0x2E39 / 0x261C | band-pass constants written by crystal-profile code (13 / 12.8 MHz style tables); commented LPF alternatives 0xEAAB, 0xE71D, 0xE30E sit beside them | SINGLE | [S0077 src/driver/bk4829.c#L403], [S0077 src/driver/bk4829.c#L415], [S0077 src/driver/bk4829.c#L445] |

## Notes

- Only the reset value (vendor default table) is known for this register; no other examined source describes or writes it. DS
- fagci k1-scaner also writes 0xE555 for its LPF IF mode (with REG_1C = 0x01C0) and as part of its init. [S0077 src/driver/bk4829.c#L579], [S0077 src/driver/bk4829.c#L1515] SINGLE

See also (source conflicts): [C044](../../conflicts.md#c044) IF selector register on BK4829 (REG_3D vs REG_1D).
