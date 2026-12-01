---
reg: 0x53
chip: bk4829
name: ALC time constant and detection frame
access: RW
reset: 0x1130
documented_by_vendor: true
---

# REG_53: ALC time constant and detection frame

ALC (AF level controller) time constants [S0486 p.29-30]: bits 5:3 release time and bits 2:0 attack time (000 = 0 ms, 001 = 6 ms, 010 = 12 ms, 011 = 24 ms, 100 = 48 ms, 101 = 96 ms, 110 = 192 ms, 111 = 384 ms), bits 4:2 ALC amplitude-detection frame length (000 = 0 ms, 001 = 2 ms, 010 = 4 ms ... 100 = 14 ms). Reset 0x1130 [S0486 p.39].

BK4819 equivalent: no equivalent ([REG_53](../../bk4819/registers/REG_53.md)). Not documented in the BK4819 register manual (S0466 lists only a reset value, 0xE66C). Reset differs: BK4829 0x1130 [S0486 p.39] vs BK4819 0xE66C [S0466 p.25].

Reset value (whole word): 0x1130 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 5:3 | ALC_RELEASE | RW | 0x2 (word default 0x6) | ALC release time constant (code 0 = 0 ms, 1 = 6 ms, 2 = 12 ms ... 7 = 384 ms) | DS | [S0486 p.29-30] |
| 2:0 | ALC_ATTACK | RW | 0x1 | ALC attack time constant, same codes | DS | [S0486 p.29-30] |
| 4:2 | ALC_FRAME_LEN | RW | 4 | ALC amplitude-detection frame length: 000 = 0 ms, 001 = 2 ms, 010 = 4 ms ... 100 = 14 ms | DS | [S0486 p.29-30] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x2028 | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L192], [S0046 openocd/fw_annotated.c#L19432], [S0096 src/drivers/bk4829.c#L214], [S0084 drivers/bk4829/src/lib.rs#L126], [S0095 v7/board/bk4829.c#L204] |

## Notes

- The vendor lists the time constant as bits 13:0 and the frame length as bits 4:2, so the two overlap in bits 4:2; the split above is our reading of the sub-field notes. INFER
- Both K1 and RT-950 Pro stock write 0x2028 at start-up [S0005 App/driver/bk4829.c#L192], [S0046 openocd/fw_annotated.c#L19432], [S0096 src/drivers/bk4829.c#L214], [S0084 drivers/bk4829/src/lib.rs#L126]. MULTI
- A kernel driver names this register ALC time constants [S0170 src/drivers/src/bk4829/registers.rs#L50]. SINGLE
- Reset inconsistency inside the vendor document: the field table gives bits 13:0 a reset of 0x11, but the full-word default table implies 0x1130 for the same bits [S0486 p.29], [S0486 p.39]. CONFLICT (see [C053](../../conflicts.md#c053), topic "REG_53 reset").

