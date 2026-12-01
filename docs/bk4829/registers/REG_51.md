---
reg: 0x51
chip: bk4829
name: CTCSS/CDCSS control
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_51: CTCSS/CDCSS control

Control of the sub-audio (CTCSS/CDCSS) transmitter and detector [S0486 p.28]: bit 15 TX enable, bit 14 GPIO0 input for CDCSS (0 = normal), bit 13 transmit negative CDCSS code (0 = positive), bit 12 mode (1 = CTCSS, 0 = CDCSS), bit 11 CDCSS length (1 = 24 bit, 0 = 23 bit), bit 10 1050 Hz detection mode (1 = detect 1050/4 Hz, CTC1 must be set to that), bit 9 auto CDCSS bandwidth (1 = disable), bit 8 auto CTCSS bandwidth (0 = enable), bits 6:0 TX gain 1 (0 = min, 0x7F = max). Reset 0x0000 [S0486 p.39].

BK4819 equivalent: same ([REG_51](../../bk4819/registers/REG_51.md)). Identical definition and reset value [S0466 p.19].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | TX_CXCSS_EN | RW | 0 | 1=Enable Tx CTCSS/CDCSS; 0=Disable | DS | [S0486 p.28] |
| 14 | GPIO0_IN_FOR_CDCSS | RW | 0 | 1= GPIO0 (PIN2) Input for CDCSS; 0=Normal Mode. | DS | [S0486 p.28] |
| 13 | TX_NEG_CDCSS | RW | 0 | 1=Transmit negative CDCSS code 0=Transmit positive CDCSS code | DS | [S0486 p.28] |
| 12 | MODE_CTCSS | RW | 0 | CTCSS/CDCSS mode selection. 1=CTCSS, 0=CDCSS | DS | [S0486 p.28] |
| 11 | CDCSS_24BIT | RW | 0 | CDCSS 24/23bit selection. 1=24bit, 0=23bit | DS | [S0486 p.28] |
| 10 | DETECT_1050HZ | RW | 0 | 1050Hz Detection Mode. 1=1050/4 Detect Enable, CTC1 should be set to 1050/4 Hz | DS | [S0486 p.28] |
| 9 | AUTO_CDCSS_BW_DIS | RW | 0 | Auto CDCSS Bw Mode. 1=Disable; 0=Enable. | DS | [S0486 p.28] |
| 8 | AUTO_CTCSS_BW_DIS | RW | 0 | Auto CTCSS Bw Mode. 0=Enable; 1=Disable | DS | [S0486 p.28] |
| 6:0 | CXCSS_TX_GAIN1 | RW | 0 | CTCSS/CDCSS Tx Gain1 Tuning. 0=min; 0x7F=max | DS | [S0486 p.28] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9040 | CTCSS transmit tone: enable, CTCSS mode, auto bandwidths, gain 0x40 (K1) | MULTI | [S0005 App/driver/bk4829.c#L1509], [S0046 openocd/fw_annotated.c#L19662], [S0095 v7/board/bk4829.c#L588] |
| 0x9440 | CTCSS tone with 1050/4 Hz detection mode (K1, 262.5 Hz word 2625) | SINGLE | [S0005 App/driver/bk4829.c#L556] |
| 0xA033 | DCS/CDCSS code word send: enable, negative bit 13, CDCSS mode, gain 0x33 = 51 | MULTI | [S0005 App/driver/bk4829.c#L496], [S0084 drivers/bk4829/src/lib.rs#L216-L217] |
| 0x8040 | CDCSS 134.4 Hz tail (TX enable, CDCSS mode, gain 0x40) | MULTI | [S0005 App/driver/bk4829.c#L1461], [S0046 openocd/fw_annotated.c#L19646], [S0129 src/drivers/bk48x9/bk4829.c#L100] |
| 0x8020 | CDCSS receive/transmit setup, gain 0x20 (stock K1; UV-K10 Pro uses 0x8820 for 24-bit raw codes) | MULTI | [S0046 openocd/fw_annotated.c#L19539], [S0095 v7/board/bk4829.c#L601] |
| 0xA000 + gain / 0x8000 + gain | DCS transmit: bit 13 set for a normal code (the chip sends inverted when it is clear), normal and inverted RX/TX words; gain 51 for receive | SINGLE | [S0084 drivers/bk4829/src/tx.rs#L21-L22], [S0084 drivers/bk4829/src/tx.rs#L134], [S0083 manual/16-tones.md#L67-L69] |
| 0x0300 | Scan/detector mode: no TX, CDCSS mode, both auto bandwidths disabled (bits 9:8) | MULTI | [S0046 openocd/fw_annotated.c#L18583], [S0005 App/driver/bk4829.c#L1643-L1651], [S0096 src/drivers/bk4829.c#L589] |
| 0x0000 | Sub-audio off | MULTI | [S0005 App/driver/bk4829.c#L1248], [S0046 openocd/fw_annotated.c#L18583], [S0084 drivers/bk4829/src/lib.rs#L502] |
| 0x9000 + gain | Tail elimination tone (55 Hz) at key-up: TX enable, CTCSS mode | SINGLE | [S0084 drivers/bk4829/src/tx.rs#L144], [S0083 manual/16-tones.md#L74] |

## Notes

- TX gain 1 is taken from the calibration (one byte for CTCSS and another for DCS) in RT-950 Pro stock [S0083 manual/16-tones.md#L34]. SINGLE
- Receive with a CTCSS detector uses the same register: mode 1 << 12, auto bandwidths, gain 74 and no TX enable bit [S0084 drivers/bk4829/src/lib.rs#L507-L511]. SINGLE
- Bit 11 = 1 (24-bit CDCSS) selects raw 24-bit code reception in one firmware (0x8820) [S0095 v7/board/bk4829.c#L601]. SINGLE

**GPIO labels:** this page uses the V1.1/BK4829-datasheet pin labels (GPIO0 = PIN2 ... GPIO6 = PIN28). Conflict [C010](../../conflicts.md#c010) (GPIO numbering) applies to BK4829 as well as BK4819: the 2021 V3 list and stock firmware use the legacy labels (PIN28 = GPIO0 ... PIN2 = GPIO6), so legacy label n = 6 - n shown here; pin number and register bit position are identical under both labelings. [S0486 p.16-19] [S0471 p.7] DS

See also (source conflicts): [C010](../../conflicts.md#c010) GPIO numbering (pin to GPIOn label and register bits); [C048](../../conflicts.md#c048) REG_51[13] DCS transmit polarity.
