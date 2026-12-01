---
reg: 0x21
chip: bk4829
name: DTMF / SelCall detector setting
access: unknown
reset: 0x06D8
documented_by_vendor: false
vendor_reset_listed: true
---

# REG_21: DTMF / SelCall detector setting

Not described by the vendor; reset 0x06D8 [S0486 p.38]. Written with 0x06D8 when DTMF detection is turned on by K1 stock and firmware [S0005 App/driver/bk4829.c#L970], [S0046 openocd/fw_annotated.c#L19048]; the UV-K10 Pro writes 0x06D8 for DTMF and 0x06FD for SelCall [S0095 v7/board/bk4829.c#L799].

BK4819 equivalent: same ([REG_21](../../bk4819/registers/REG_21.md)). Reset value only; identical reset 0x06D8 on the BK4819 [S0466 p.25].

Reset value (whole word): 0x06D8 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | DTMF_DETECT_SETTING | RW | 0x06D8 | Written 0x06D8 when DTMF detection is enabled (0x06FD for SelCall on one firmware); role inferred from use | INFER | [S0005 App/driver/bk4829.c#L970], [S0095 v7/board/bk4829.c#L799] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x06D8 | `BK4819_EnableDTMF` | MULTI | [S0005 App/driver/bk4829.c#L970], [S0046 openocd/fw_annotated.c#L19048] |

## Notes

- The role (DTMF/SelCall decoder threshold) is inferred from where it is written. INFER

