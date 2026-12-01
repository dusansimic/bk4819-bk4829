---
reg: 0x09
chip: bk4829
name: DTMF / SelCall symbol coefficient
access: RW
reset: unknown
documented_by_vendor: true
---

# REG_09: DTMF / SelCall symbol coefficient

Loads the detector coefficient of one DTMF/SelCall symbol: bits 15:12 = symbol index, bits 7:0 = coefficient [S0486 p.5]. A full DTMF set of 16 writes is made at start-up by K1 stock firmware [S0046 openocd/fw_annotated.c#L19403], [S0046 openocd/fw_annotated.c#L19418] and by the open-source derivatives; one RT-950 Pro driver writes the same 16 words when DTMF detection is enabled [S0084 drivers/bk4829/src/lib.rs#L564-L566].

BK4819 equivalent: same ([REG_09](../../bk4819/registers/REG_09.md)). Identical definition [S0466 p.5].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | SYMBOL | RW | - | Symbol index 0..15 | DS | [S0486 p.5] |
| 7:0 | COEFF | RW | - | Detection coefficient for that symbol | DS | [S0486 p.5] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x006F, 0x106B, 0x2067, 0x3062, 0x4050, 0x5047, 0x603A, 0x702C, 0x8041, 0x9037, 0xA025, 0xB017, 0xC0E4, 0xD0CB, 0xE0B5, 0xF09F | The 16 coefficient words in order, index in bits 15:12 (coefficients 111, 107, 103, 98, 80, 71, 58, 44, 65, 55, 37, 23, 228, 203, 181, 159) | MULTI | [S0005 App/driver/bk4829.c#L159], [S0046 openocd/fw_annotated.c#L19418], [S0084 drivers/bk4829/src/lib.rs#L138-L141], [S0095 v7/board/bk4829.c#L157] |

## Notes

- The RT-950 Pro stock initialisation does not contain the loop of REG_09 writes (present in V0.18, removed by V0.27) [S0096 src/drivers/bk4829.c#L234-L235]; the Ferrite driver writes the table only when DTMF detection is turned on [S0084 drivers/bk4829/src/lib.rs#L562-L568]. SINGLE
- After the table, DTMF detection is enabled with REG_24 and REG_70 tone settings, see those pages. SINGLE

