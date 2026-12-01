---
reg: 0x1F
chip: bk4829
name: PLL charge-pump bits
access: RW
reset: 0x5454
documented_by_vendor: true
---

# REG_1F: PLL charge-pump bits

Bits 3:0 are the PLL charge-pump setting [S0486 p.10]. K1 firmware writes 0xC65A and RT-950 Pro firmware 0x865A at start-up [S0005 App/driver/bk4829.c#L181], [S0046 openocd/fw_annotated.c#L19422], [S0096 src/drivers/bk4829.c#L203], [S0084 drivers/bk4829/src/lib.rs#L124].

BK4819 equivalent: differs (see below) ([REG_1F](../../bk4819/registers/REG_1F.md)). The BK4819 document names bit groups 15:12 (VCO regulator), 11:8 (CP bit 0), 7:6 and 5:4 (PLL R bits) and 3:0 (CP bit 1) [S0466 p.7-8]; the BK4829 table documents only bits 3:0. Reset differs: BK4829 0x5454 [S0486 p.40] vs BK4819 0xA656 [S0466 p.26].

Reset value (whole word): 0x5454 [S0486 p.40] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 3:0 | PLL_CP | RW | 0b1000 | PLL CP bit. | DS | [S0486 p.10] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xC65A | `BK4819_Init`, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L181], [S0046 openocd/fw_annotated.c#L19422], [S0095 v7/board/bk4829.c#L201] |
| 0x865A | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L203], [S0084 drivers/bk4829/src/lib.rs#L124] |

## Notes

- The two start-up values differ only in bit 14 (0xC65A vs 0x865A); K1 stock sets it, RT-950 Pro stock does not. Reason not documented. INFER
- Reset inconsistency inside the vendor document: the field table gives bits 3:0 a reset of 0x8, but the full-word default table implies 0x4 for the same bits [S0486 p.10], [S0486 p.40]. CONFLICT (see [C053](../../conflicts.md#c053), topic "REG_1F reset").

