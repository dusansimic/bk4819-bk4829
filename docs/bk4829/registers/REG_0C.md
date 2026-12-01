---
reg: 0x0C
chip: bk4829
name: Receive status
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0C: Receive status

Read-only status word [S0486 p.7-8]: bit 0 interrupt request, bit 1 squelch result (1 = link / signal present), bit 2 VOX, bit 4 CTC3 (62 Hz) received, bits 11:10 CTC2 (55 Hz) / CTC1 received, bits 13:12 CTCSS phase-shift received (00 none, 01 120 deg, 10 180 deg, 11 240 deg), bit 14 CDCSS positive code received, bit 15 CDCSS negative code received. Drivers read it in the interrupt service ([S0084 drivers/bk4829/src/lib.rs#L493] and the Status decode [S0084 drivers/bk4829/src/lib.rs#L472-L483]).

BK4819 equivalent: differs (see below) ([REG_0C](../../bk4819/registers/REG_0C.md)). As the BK4819 definition [S0466 p.6] plus bit 4 (CTC3 received), which exists only in the BK4829 table.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CDCSS_NEG | R | - | CDCSS negative code received (vendor row reads "<14>: positive, <15>: negative") | DS | [S0486 p.7-8] |
| 14 | CDCSS_POS | R | - | CDCSS positive code received | DS | [S0486 p.7-8] |
| 13:12 | CTCSS_PHASE_SHIFT | R | - | Phase shift received: 00 none, 01 CTCSS0 120 deg, 10 180 deg, 11 240 deg | DS | [S0486 p.7-8] |
| 11 | CTC2_RX | R | - | CTC2 (55 Hz tail) received | DS | [S0486 p.7-8] |
| 10 | CTC1_RX | R | - | CTC1 received | DS | [S0486 p.7-8] |
| 4 | CTC3_RX | R | - | CTC3 (62 Hz tail) received | DS | [S0486 p.7-8] |
| 2 | VOX | R | - | VOX indicator: 0 no, 1 yes | DS | [S0486 p.7-8] |
| 1 | SQUELCH | R | - | Squelch result: 1 = link (open), 0 = loss | DS | [S0486 p.7-8] |
| 0 | IRQ | R | - | Interrupt request pending (1 = request) | DS | [S0486 p.7-8] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The vendor row is written REG_0C<10:11>; read as bits 11:10. [S0486 p.7-8] DS
- A DCS match is evaluated per polarity: a normal code sets bit 14, an inverted code bit 15; one firmware opens its squelch only for the channel's configured polarity [S0083 manual/16-tones.md#L70]. SINGLE
- A read of 0xFFFF indicates a bus fault and is treated as no data by one firmware [S0095 v7/board/bk4829.c#L847-L852]. SINGLE

See also (source conflicts): [C014](../../conflicts.md#c014) REG_02 / REG_3F interrupt naming (squelch and CTCSS/CDCSS found vs lost); [C045](../../conflicts.md#c045) Squelch state source on K1 (REG_0C<1> vs events); [C063](../../conflicts.md#c063) RSSI register on RT-950 Pro (S0096).
