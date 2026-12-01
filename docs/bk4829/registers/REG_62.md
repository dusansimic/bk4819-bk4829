---
reg: 0x62
chip: bk4829
name: Signal strength after RX ADC
access: R
reset: unknown
documented_by_vendor: true
---

# REG_62: Signal strength after RX ADC

Read-only: bits 14:8 give the signal strength measured after the RX ADC, one dB per LSB [S0486 p.33]. A kernel driver reads the same register as two bytes: bits 15:8 LNA peak RSSI, bits 7:0 AGC RSSI [S0170 src/drivers/src/bk4829.rs#L595-L601].

BK4819 equivalent: no equivalent ([REG_62](../../bk4819/registers/REG_62.md)). Not in the BK4819 register manual.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:8 | RX_SIGNAL_STRENGTH | R | - | Signal Strength after RxADC. Lsb->dB | DS | [S0486 p.33] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Not used by K1/RT-950 firmware. SINGLE

See also (source conflicts): [C032](../../conflicts.md#c032) REG_62 byte assignment.
