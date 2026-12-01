---
reg: 0x52
chip: bk4829
name: CTCSS tail mode and detection thresholds
access: RW
reset: 0x028F
documented_by_vendor: true
---

# REG_52: CTCSS tail mode and detection thresholds

Bit 15 enables the phase-shift (120/180/240 degree) CTCSS tail or the 134.4 Hz tail in CDCSS mode; on receive, setting it clears the phase-shift detection. Bits 14:13 (valid only when bit 15 = 1) choose the tail: 00 = 134.4 Hz tail in CDCSS mode, 01 = CTCSS0 120 deg, 10 = 180 deg, 11 = 240 deg. Bit 12 chooses the detection threshold unit (1 = about 0.1 %, 0 = 0.1 Hz). Bits 11:6 are the CTCSS found threshold, bits 5:0 the CTCSS lost threshold [S0486 p.29]. Reset 0x028F [S0486 p.39].

BK4819 equivalent: same ([REG_52](../../bk4819/registers/REG_52.md)). Identical definition and reset value [S0466 p.19-20].

Reset value (whole word): 0x028F [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | TAIL_SHIFT_EN | RW | 0 | Enable 120/180/240 degree shift CTCSS or 134.4Hz Tail when CDCSS mode. When Rx, you can set this bit=1 to clear CTCSS Phase Shift Detect. 0=Normal, 1=Enable | DS | [S0486 p.29] |
| 14:13 | TAIL_MODE | RW | 0b00 | CTCSS tail mode selection (only valid when | DS | [S0486 p.29] |
| 12 | DETECT_THR_UNIT | RW | 0 | CTCSS Detection Threshold Mode, 1=~0.1%; 0=0.1 Hz | DS | [S0486 p.29] |
| 11:6 | CTCSS_FOUND_THR | RW | 0x0A | CTCSS found detect threshold. | DS | [S0486 p.29] |
| 5:0 | CTCSS_LOST_THR | RW | 0x0F | CTCSS lost detect threshold. | DS | [S0486 p.29] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x028F | Default thresholds (found 0x0A, lost 0x0F), tail off; written before transmit | MULTI | [S0005 App/driver/bk4829.c#L1204], [S0046 openocd/fw_annotated.c#L20017], [S0129 src/drivers/bk48x9/bk4829.c#L120] |
| 0x828F + (phase << 13) | Phase-shift tail: phase 0 = 134.4 Hz, 1 = 120 deg, 2 = 180 deg, 3 = 240 deg; 0xC28F is phase 2 (180 deg) | MULTI | [S0005 App/driver/bk4829.c#L1452], [S0046 openocd/fw_annotated.c#L19645], [S0129 src/drivers/bk48x9/bk4829.c#L99], [S0538 src/drivers/bsp/bk4829.c#L1475] |
| 0x008F | Same thresholds as 0x028F but with bit 9 cleared (receive setup on UV-K10 Pro; stock value 143) | MULTI | [S0095 v7/board/bk4829.c#L591], [S0046 openocd/fw_annotated.c#L19572] |
| 0x0292 | CTCSS receive: threshold 0x0A / 0x12 | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L511] |

## Notes

- After tail elimination the thresholds are restored by a read-modify-write that keeps bits 12:0 [S0084 drivers/bk4829/src/tx.rs#L141-L151]. SINGLE
- 0x028F = 0000 0010 1000 1111: found threshold 0x0A, lost threshold 0x0F, matching the vendor field resets. DS

