---
reg: 0x7E
chip: bk4829
name: AGC fix mode and DC filter bandwidth
access: RW
reset: 0x302E
documented_by_vendor: true
---

# REG_7E: AGC fix mode and DC filter bandwidth

Bit 15 = AGC fix mode (1 = fixed, 0 = auto), bits 14:12 = AGC fix index (011 = maximum gain, then 010, 001, 000, 111, 110, 101, 100 = minimum), bits 5:3 = DC filter bandwidth for TX (mic input), bits 2:0 = DC filter bandwidth for RX (IF input); 000 = bypass [S0486 p.37]. Reset 0x302E [S0486 p.39]. Start-up value 0x303E (AGC auto, index 3, TX DC filter code 7, RX code 6) [S0005 App/driver/bk4829.c#L193], [S0046 openocd/fw_annotated.c#L19433], [S0096 src/drivers/bk4829.c#L215].

BK4819 equivalent: same ([REG_7E](../../bk4819/registers/REG_7E.md)). Identical field definitions; bits 14:12 of the BK4819 table list only 011 (max) and 100 (min) [S0466 p.23-24].

Reset value (whole word): 0x302E [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | AGC_FIX_MODE | RW | 0 | AGC Fix Mode. 1=Fix; 0=Auto. | DS | [S0486 p.37] |
| 14:12 | AGC_FIX_INDEX | RW | 0b011 | AGC Fix Index. 011=Max, then 010,001,000,111,110,101,100(min). | DS | [S0486 p.37] |
| 5:3 | DC_FILTER_BW_TX | RW | 0b101 | DC Filter Band Width for Tx (MIC In). 000=Bypass DC filter; | DS | [S0486 p.37] |
| 2:0 | DC_FILTER_BW_RX | RW | 0b110 | DC Filter Band Width for Rx (IF In). 000=Bypass DC filter; | DS | [S0486 p.37] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (reg and not 0x38) + 0x28 | Restore the TX DC-filter bandwidth to code 5 after bypass modes | MULTI | [S0005 App/driver/bk4829.c#L1190], [S0129 src/drivers/bk48x9/bk4829.c#L129] |
| 0x303E | `BK4819_Init`, start-up init table, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L193], [S0046 openocd/fw_annotated.c#L19433], [S0096 src/drivers/bk4829.c#L215], [S0084 drivers/bk4829/src/lib.rs#L126], [S0095 v7/board/bk4829.c#L204] |
| 0x3029 | k1-scaner init (comment: 0x302E with TX DC-cut before ALC; i.e. DC filter field differs from 0x303E) | SINGLE | [S0077 src/driver/bk4829.c#L1538] |

## Notes

- Reading REG_7E tells the active AGC gain index: gain table index 0..3, or -1 for the BK4819 table entry at REG_14 when the index field is negative [S0005 App/driver/bk4829.c#L415-L430]. SINGLE
- A function that forces the index sets bit 15 and the index field (0x3000 for index 3) [S0129 src/drivers/bk48x9/bk4829.c#L34], [S0005 App/driver/bk4829.c#L335-L340]. MULTI

See also (source conflicts): [C037](../../conflicts.md#c037) REG_7E signal-strength width.
