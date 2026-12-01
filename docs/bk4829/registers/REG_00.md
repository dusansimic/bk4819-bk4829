---
reg: 0x00
chip: bk4829
name: Soft reset and chip ID
access: RW
reset: 0x4829  # vendor table prints 48x9
documented_by_vendor: true
---

# REG_00: Soft reset and chip ID

Bit 15 is the soft-reset control: 1 resets the chip, 0 is normal operation [S0486 p.3]. Every examined start-up sequence writes 0x8000 and then 0x0000 as its first two register writes. The register reads back as the chip ID; the vendor default table prints the reset value as "48x9" [S0486 p.38], and a BK4829 driver documents the ID as 0x4829 ([S0084 drivers/bk4829/src/lib.rs#L326]).

BK4819 equivalent: differs (see below) ([REG_00](../../bk4819/registers/REG_00.md)). Same soft-reset bit; the ID reads 0x4829 here instead of 0x4819 [S0466 p.4].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | SOFT_RESET | RW | 0 | Soft Reset. 1=Reset; 0=Normal. | DS | [S0486 p.3] |
| 14:0 | CHIP_ID | R | 0x4829 (INFER) | Chip identification bits; reads 0x4829 when bit 15 is clear. Vendor shows only "48x9" | INFER | [S0084 drivers/bk4829/src/lib.rs#L326] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | `BK4819_Init`, `BK48X9_BeginInit`, start-up init table (+2 more) | MULTI | [S0005 App/driver/bk4829.c#L107], [S0046 openocd/fw_annotated.c#L19390], [S0096 src/drivers/bk4829.c#L191], [S0084 drivers/bk4829/src/lib.rs#L123], [S0170 src/drivers/src/bk4829.rs#L772], [S0095 v7/board/bk4829.c#L195] |
| 0x8000 | `BK4819_Init`, `BK48X9_BeginInit`, start-up init table (+2 more) | MULTI | [S0005 App/driver/bk4829.c#L106], [S0046 openocd/fw_annotated.c#L19389], [S0096 src/drivers/bk4829.c#L190], [S0084 drivers/bk4829/src/lib.rs#L123], [S0170 src/drivers/src/bk4829.rs#L770], [S0095 v7/board/bk4829.c#L195] |

## Notes

- The vendor default table prints the nibble pair as `x`, so only 0x48?9 is vendor-stated; 0x4829 comes from a driver doc comment and the chip name ([S0084 drivers/bk4829/src/lib.rs#L326]). INFER
- The mentanah register header lists REG_00 reset as 0x0000, which only reflects the documented bit 15 ([S0532 App/driver/bk4829-regs.h#L108]). SINGLE
- Sequence: write 0x8000, write 0x0000, then continue with the init table (no delay is used between the two writes by any examined source) [S0005 App/driver/bk4829.c#L106], [S0046 openocd/fw_annotated.c#L19389], [S0084 drivers/bk4829/src/lib.rs#L123]. MULTI

See also (source conflicts): [C053](../../conflicts.md#c053) BK4829 vendor reset values: field table vs full-word default table.
