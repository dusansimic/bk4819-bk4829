---
reg: 0x0C
chip: bk4819
name: Live status
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0C: Live status (interrupt request, squelch, VOX, CTCSS/CDCSS)

Read-only snapshot of the main decision flags. It is the register every firmware polls: bit 0 tells that an interrupt is pending (then read/clear [REG_02](REG_02.md)); bit 1 is the squelch decision; the upper bits report sub-audio decode results. [S0466 p.6] [S0463 p.14, p.26, p.30]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CDCSS_NEG | R | - | negative (inverted) CDCSS code received | DS | [S0466 p.6], [S0463 p.14] |
| 14 | CDCSS_POS | R | - | positive CDCSS code received | DS | [S0466 p.6], [S0463 p.14] |
| 13:12 | CTCSS_PHASE | R | - | CTCSS phase shift received: 00 none, 01 120 deg, 10 180 deg, 11 240 deg | DS | [S0466 p.6], [S0463 p.14] |
| 11 | CTC2_RX | R | - | CTC2 (55 Hz tail) received | DS | [S0466 p.6] (field printed "<10:11>"), [S0463 p.14] |
| 10 | CTC1_RX | R | - | CTC1 (main CTCSS) received | DS | [S0466 p.6], [S0463 p.14] |
| 2 | VOX | R | - | VOX active (0 no, 1 yes) | DS | [S0466 p.6], [S0463 p.22] |
| 1 | SQUELCH | R | - | squelch result: 1 = link (open), 0 = loss (closed) | DS | [S0466 p.6], [S0463 p.26] |
| 0 | INT_REQUEST | R | - | 1 = interrupt request pending | DS | [S0466 p.6], [S0463 p.30] |
| 9:3 | (undocumented) | R | - | not described | DS | [S0466 p.6] |

The V1.1 table prints the bit-11/10 row as "<10:11>"; the sub-fields are <11> CTC2 and <10> CTC1. [S0466 p.6]

## Values used in practice

| Expression | Context | Conf. | Sources |
|---|---|---|---|
| REG_0C & 1 | "interrupt pending" poll in the interrupt loop and FSK send timeout | MULTI | [S0001 app/app.c#L509], [S0001 driver/bk4819.c#L856], [S0086 src/bk_5tone.c#L94], [S0070 docs/bk4819.md#L289] |
| (REG_0C >> 1) & 1 | squelch open test | MULTI | [S0086 src/bk_driver.c#L598-L606], [S0225 driver/bk4819.c#L498-L505], [S0065 firmware/src/bk4819.c#L202-L203], [S0070 docs/bk4819.md#L290] |
| (REG_0C >> 14) & 3 | CDCSS code type: 1 = positive, 2 = negative | MULTI | [S0001 driver/bk4819.c#L823-L826], [S0070 docs/bk4819.md#L293-L294] |
| (REG_0C >> 10) & 3 | CTCSS/tail type: bit 0 = CTC1, bit 1 = CTC2 | MULTI | [S0001 driver/bk4819.c#L828-L831], [S0086 src/bk_driver.c#L610-L617] |
| (REG_0C >> 12) & 3 | phase-shift tail type | SINGLE | [S0086 src/bk_driver.c#L622-L629] |
| REG_0C high byte & 0x44 | "sub-tone detected" = CDCSS positive or CTC1 | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L456-L459] |
| bit 2 | VOX state | SINGLE | [S0086 src/bk_driver.c#L641-L651] |

## Notes

- The Beken reference driver comment assigns bit 15 to "DCS_P" and bit 14 to "DCS_N", the opposite of the vendor table, but its code returns bit 14 as value 1 ("positive code") and bit 15 as value 2 ("negative"), matching the vendor table. [S0086 src/bk_driver.c#L631-L639] [S0466 p.6]
- The RT-470X stock firmware debounces the squelch bit with eight consecutive polls before opening audio. [S0070 docs/bk4819.md#L296] SINGLE
- Squelch thresholds that drive bit 1 are programmed in REG_4D/4E/4F/78 (K2b slice).
- Application note: the interrupt line (any GPIO set to type 1) or polling REG_0C[0] gives the request; clear it by writing any value to REG_02 and only then read the vector (REG_02), as the vendor flow requires. [S0453 p.16] DS

See also (source conflicts): [C014](../../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost); [C060](../../conflicts.md#c060) Other incorrect source comments and code behaviour.
