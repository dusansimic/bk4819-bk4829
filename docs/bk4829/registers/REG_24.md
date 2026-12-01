---
reg: 0x24
chip: bk4829
name: DTMF / SelCall enable and mode
access: RW
reset: 0x8C5E
documented_by_vendor: true
---

# REG_24: DTMF / SelCall enable and mode

Bit 5 enables DTMF/SelCall detection, bit 4 selects DTMF (1) or SelCall (0), bits 3:0 give the maximum symbol count for SelCall [S0486 p.10]. Reset 0x8C5E [S0486 p.38]. The BK4829 table documents only bits 5:0; implementations also write bit 15, a threshold in bits 14:7 and bit 6 (always 1), as on BK4819 ([REG_24](../../bk4819/registers/REG_24.md)).

BK4819 equivalent: same ([REG_24](../../bk4819/registers/REG_24.md)). Identical definition and reset value [S0466 p.8].

Reset value (whole word): 0x8C5E [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | (undocumented) | RW | 1 | always written as 1 by BK4829 implementations (K1 reference driver names it unknown bit 15) | SINGLE | [S0005 App/driver/bk4829.c#L970-L998], [S0095 v7/board/bk4829.c#L800] |
| 14:7 | THRESHOLD (not in S0486) | RW | 0x18 (from reset) | DTMF detection threshold, 8-bit field; stock K1/UV-K10 0x8C7E = 24, K1 reference driver tries 130, Rust driver 0x87FF = 15; width per [C067](../../conflicts.md#c067) | CONFLICT | [S0005 App/driver/bk4829.c#L970-L998], [S0095 v7/board/bk4829.c#L800], [S0084 drivers/bk4829/src/lib.rs#L567], [S0486 p.38] |
| 6 | (undocumented) | RW | 1 | always written as 1 (0x8C7E, 0x8C2E and 0x87FF all have bit 6 set) | SINGLE | [S0005 App/driver/bk4829.c#L970-L998], [S0095 v7/board/bk4829.c#L800], [S0084 drivers/bk4829/src/lib.rs#L567] |
| 5 | DTMF_SELCALL_EN | RW | 0 | DTMF/SelCall Enable. 1=Enable; 0=Disable. | DS | [S0486 p.10] |
| 4 | DTMF_MODE | RW | 1 | DTMF or SelCall Detection Mode. 1=for DTMF; 0=for SelCall. | DS | [S0486 p.10] |
| 3:0 | SELCALL_MAX_SYMBOLS | RW | 0xe | Max Symbol Number for SelCall Detection. | DS | [S0486 p.10] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | `BK4819_DisableDTMF`, `BK48X9_Squelch`, `set_demodulator` | MULTI | [S0005 App/driver/bk4829.c#L964], [S0046 openocd/fw_annotated.c#L19138], [S0095 v7/board/bk4829.c#L309] |
| 0x87FF | `dtmf_rx` | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L567] |
| 0x8C7E | stock firmware write | SINGLE | [S0046 openocd/fw_annotated.c#L19049] |

## Notes

- K1 firmware writes 0 to disable detection [S0005 App/driver/bk4829.c#L964]; K1 stock enables DTMF reception with 0x8C7E (bits 5 and 4 set, 14 symbols) [S0046 openocd/fw_annotated.c#L19049], UV-K10 Pro uses 0x8C7E for DTMF and 0x8C2E for SelCall [S0095 v7/board/bk4829.c#L800]. MULTI
- A Rust driver enables DTMF detection with 0x87FF together with REG_70 = 0xC5C5 and the coefficient table [S0084 drivers/bk4829/src/lib.rs#L564-L568]. SINGLE

See also (source conflicts): [C067](../../conflicts.md#c067) threshold field width; [C041](../../conflicts.md#c041) DTMF decoder threshold and symbol count (REG_24).
