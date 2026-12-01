---
reg: 0x14
chip: bk4829
name: RX AGC gain table entry -1
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_14: RX AGC gain table entry -1

Receive AGC gain entry for index -1; layout identical to REG_10 ([REG_10](REG_10.md)) [S0486 p.9]. Index order from maximum to minimum gain is 3, 2, 1, 0, -1 [S0486 p.9].

BK4819 equivalent: same ([REG_14](../../bk4819/registers/REG_14.md)). Identical definition and reset value [S0466 p.7].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:8 | LNA_GAIN_SHORT | RW | - | As REG_10[9:8] | DS | [S0486 p.9] |
| 7:5 | LNA_GAIN | RW | - | As REG_10[7:5] | DS | [S0486 p.9] |
| 4:3 | MIXER_GAIN | RW | - | As REG_10[4:3] | DS | [S0486 p.9] |
| 2:0 | PGA_GAIN | RW | - | As REG_10[2:0] | DS | [S0486 p.9] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0210 | `BK4819_Init`, `BK4819_InitAGC`, start-up init table (+1 more) | MULTI | [S0005 App/driver/bk4829.c#L118], [S0046 openocd/fw_annotated.c#L19397], [S0096 src/drivers/bk4829.c#L197], [S0084 drivers/bk4829/src/lib.rs#L124], [S0095 v7/board/bk4829.c#L197] |
| 0x0000 | `BK4819_InitAGC` | SINGLE | [S0538 src/drivers/bsp/bk4829.c#L397] |
| 0x0019 | `BK4819_InitAGC` | SINGLE | [S0538 src/drivers/bsp/bk4829.c#L401] |

## Notes

- The vendor row spans bits 15:0; only bits 9:0 are described. DS

See also (source conflicts): [C018](../../conflicts.md#c018) LNA short gain steps (REG_10..REG_14 bits 9:8).
