---
reg: 0x47
chip: bk4829
name: AF output select
access: RW
reset: 0x6140
documented_by_vendor: true
---

# REG_47: AF output select

Bit 13 = AF output inverse mode, bits 11:8 = AF output selection (0 = mute, 1 = normal AF out, 2 = tone out for RX (tone 1 enabled first), 3 = beep out for TX (tone 1 enabled and REG_03 bit 9 set to enable AF), 6 = CTCSS/CDCSS out for RX test, 8 = FSK out for RX test, others reserved), bit 0 = bypass all AF TX filters [S0486 p.26]. Reset 0x6140 [S0486 p.38]. Every examined firmware writes the whole register as 0x6042 plus the route in bits 11:8 [S0005 App/driver/bk4829.c#L845], [S0084 drivers/bk4829/src/lib.rs#L422], [S0046 openocd/fw_annotated.c#L18869], [S0129 src/drivers/bk48x9/bk4829.c#L56], [S0170 src/drivers/src/bk4829.rs#L277].

BK4819 equivalent: same ([REG_47](../../bk4819/registers/REG_47.md)). Same field definition [S0466 p.17-18]; reset 0x6140 on both.

Reset value (whole word): 0x6140 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13 | AF_OUT_INVERSE | RW | 1 | AF output inverse mode (1 = inverse) | DS | [S0486 p.26] |
| 11:8 | AF_OUT_SELECT | RW | 0x1 | 0 = mute, 1 = normal AF out, 2 = tone out for RX (enable tone 1 first), 3 = beep out for TX (enable tone 1 first and set REG_03[9] = 1), 6 = CTCSS/CDCSS out for RX test, 8 = FSK out for RX test; others reserved | DS | [S0486 p.26] |
| 0 | AF_TX_FILTER_BYPASS_ALL | RW | 0 | 1 = bypass all AF TX filters, 0 = normal | DS | [S0486 p.26] |
| 14, 6, 1 | (undocumented) | RW | 1 | Set in the value 0x6042 used by every firmware; "undocumented bits 0x2040" per one source | INFER | [S0005 App/driver/bk4829.c#L842-L845] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6042 + (route << 8) | Normal write: route 0 mute, 1 FM audio, 2 alarm/tone, 3 beep, 4 raw, 5 USB, 7 AM, 9 BYP (see notes) | MULTI | [S0005 App/driver/bk4829.c#L845], [S0046 openocd/fw_annotated.c#L18869], [S0084 drivers/bk4829/src/lib.rs#L157] |
| 0x6342 | Sidetone while the chip transmits tones (route 3) | MULTI | [S0084 drivers/bk4829/src/tx.rs#L41], [S0095 v7/board/bk4829.c#L476] |
| 0x6142 | Route while keyed (stock) | SINGLE | [S0083 manual/15-transmitting.md#L158] |

## Notes

- Routes tried on the K1 (comments, not vendor): 4 = baseband 1 (RAW), 5 = baseband 2 (USB), 6 = CTCSS-like low-frequency audio, 7 = AM demod, 8 = FSK out, 9 = BYP, 10-15 distorted or silent [S0005 App/driver/bk4819.h#L25-L45]. SINGLE
- Route 9 is the BK4819 manual's bypass mode; it was tried for flat receive audio above 3 kHz on the BK4829 [S0083 manual/37-terminal-cps.md#L173]. SINGLE
- A beep must write REG_47 alone; clearing other registers makes tone owners fight [S0437]. SINGLE
- The RT-950 Pro driver in S0096 documents other REG_47 words (0xEB4F beep, 0xFB67 receive, from a 4-entry table at 0x0802B80C OR-ed into 0x6042), which no other source reproduces; S0084 decodes the same table as route nibbles and writes 0x6042 plus route [S0096 src/drivers/bk4829.c#L406-L415], [S0096 src/drivers/bk4829.c#L440-L446], [S0084 drivers/bk4829/src/lib.rs#L419-L422]. CONFLICT (see [C058](../../conflicts.md#c058), topic "REG_47 words in S0096")

See also (source conflicts): [C025](../../conflicts.md#c025) REG_47 AF route 4 / 5 labels; [C050](../../conflicts.md#c050) RAW / BYP receive on BK4829.
