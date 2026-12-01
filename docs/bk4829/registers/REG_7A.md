---
reg: 0x7A
chip: bk4829
name: VOX close delay
access: RW
reset: 0x889A
documented_by_vendor: true
---

# REG_7A: VOX close delay

Bits 15:12 = VOX-off detection delay, units of 128 ms [S0486 p.36]. Reset 0x889A [S0486 p.39]. K1, UV-K10 Pro and stock write 0x289A when VOX is enabled [S0005 App/driver/bk4829.c#L628], [S0095 v7/board/bk4829.c#L615], [S0046 openocd/fw_annotated.c#L19105].

BK4819 equivalent: same ([REG_7A](../../bk4819/registers/REG_7A.md)). Identical definition and reset value [S0466 p.23].

Reset value (whole word): 0x889A [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | VOX_CLOSE_DELAY | RW | 8 | VoX=0 Detection delay, *128ms | DS | [S0486 p.36] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x289A | `BK4819_EnableVox`, `write_vox_profile` | MULTI | [S0005 App/driver/bk4829.c#L628], [S0046 openocd/fw_annotated.c#L19105], [S0095 v7/board/bk4829.c#L615] |

## Notes

- 0x289A has delay field 2, the reset 0x889A has 8. INFER (decode)

See also (source conflicts): [C036](../../conflicts.md#c036) VOX off-delay unit (REG_7A).
