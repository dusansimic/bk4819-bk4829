---
reg: 0x0B
chip: bk4829
name: DTMF code / FSK sync and CRC status
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0B: DTMF code / FSK sync and CRC status

Read-only: bits 11:8 hold the last received DTMF / 5-tone symbol, bits 7 and 6 report that a negative / positive FSK sync word has been found, bit 4 is the FSK CRC result (1 = pass) [S0486 p.6-7]. Drivers read bits 11:8 after the DTMF interrupt and bit 4 after the FSK receive-finished interrupt [S0005 App/driver/bk4829.c#L1669], [S0084 drivers/bk4829/src/lib.rs#L584], [S0084 drivers/bk4829/src/lib.rs#L626].

BK4819 equivalent: same ([REG_0B](../../bk4819/registers/REG_0B.md)). Identical definition [S0466 p.5-6].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:8 | DTMF_5TONE_CODE_RECEIVED | R | - | DTMF/5Tone Code Received. | DS | [S0486 p.6] |
| 7 | FSK_RX_SYNC_NEG_FOUND | R | - | FSK Rx Sync Negative has been Found. | DS | [S0486 p.7] |
| 6 | FSK_RX_SYNC_POS_FOUND | R | - | FSK Rx Sync Positive has been Found. | DS | [S0486 p.7] |
| 4 | FSK_RX_CRC_OK | R | - | FSK Rx CRC Indicator. 1=CRC Pass; 0=CRC Fail. | DS | [S0486 p.7] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- DTMF symbol index 0-15 maps to 0123456789ABCD*# in order [S0084 drivers/bk4829/src/lib.rs#L579]. SINGLE
- A second user polls REG_0B among other status registers when diagnosing FSK sync [S0438]. SINGLE

See also (source conflicts): [C017](../../conflicts.md#c017) REG_0B[4] FSK CRC indicator polarity; [C064](../../conflicts.md#c064) DTMF receive code register on RT-950 Pro (S0096).
