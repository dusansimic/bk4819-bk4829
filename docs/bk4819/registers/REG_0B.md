---
reg: 0x0B
chip: bk4819
name: DTMF/5-tone code and FSK RX flags
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0B: DTMF / 5-tone code received and FSK RX flags

Read-only. Bits 11:8 hold the last received DTMF / SelCall symbol (read it after the "DTMF/5-tone found" interrupt); bits 7, 6 and 4 report FSK sync and CRC status. [S0466 p.5-6] [S0463 p.16, p.19]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:8 | DTMF_5TONE_CODE | R | - | received DTMF/5-tone symbol (0..15) | DS | [S0466 p.5], [S0463 p.16] |
| 7 | FSK_RX_SYNC_NEG | R | - | FSK RX sync negative has been found | DS | [S0466 p.5], [S0463 p.19] |
| 6 | FSK_RX_SYNC_POS | R | - | FSK RX sync positive has been found | DS | [S0466 p.5], [S0463 p.19] |
| 4 | FSK_RX_CRC_OK | R | - | 1 = CRC pass, 0 = CRC fail (vendor); see conflicts | CONFLICT ([C017](../../conflicts.md#c017)) | [S0466 p.6], [S0002 app/aircopy.c#L423-L437], [S0225 radio/data.c#L98-L108] |
| 12 | (undocumented) | R | - | tested by the RT-890 open firmware as a "frame/DTMF received" flag; the Beken reference code comment equates "DTMF/5-tone received flag" with REG_0B[12] | SINGLE | [S0225 radio/data.c#L98-L103], [S0086 src/bk_driver.c#L706] |
| 15:13, 5, 3:0 | (undocumented) | R | - | not described | DS | [S0466 p.5-6] |

## Values used in practice

| Value / action | Context | Conf. | Sources |
|---|---|---|---|
| (REG_0B >> 8) & 0x0F | fetch the DTMF / 5-tone symbol after the interrupt | MULTI | [S0001 driver/bk4819.c#L818-L821], [S0225 radio/data.c#L98], [S0086 src/bk_5tone.c#L78-L110] |
| REG_0B & 0x0010 == 0 | accepts an AIRCOPY packet in the original Quansheng firmware (the code comment notes the vendor doc says 1 = pass, the original checks for fail) | SINGLE | [S0002 app/aircopy.c#L423-L437] |
| REG_0B & 0x0010 != 0 | accepts the received 16-word FSK block in the RT-890 open firmware | SINGLE | [S0225 radio/data.c#L98-L108] |

## Notes

- The two firmwares disagree on the polarity of bit 4 in use; each uses a different CRC arrangement ([REG_5C](REG_5C.md) enables the hardware CRC bit; the Quansheng air-copy additionally verifies a software CRC). Unresolved; see [conflicts](../../conflicts.md#c017).
- The interrupt that announces a new symbol is [REG_02](REG_02.md) bit 11, enabled with [REG_3F](REG_3F.md) bit 11.
