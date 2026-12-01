---
reg: 0x6F
chip: bk4829
name: AF TX/RX input amplitude
access: R
reset: unknown
documented_by_vendor: true
---

# REG_6F: AF TX/RX input amplitude

Read-only: AF input amplitude in dB (bits 7:0 in the vendor table, 6:0 in the BK4819 table) [S0486 p.35]. K1 firmware reads it as the receive audio level [S0005 App/driver/bk4829.c#L1534], and a model of the K5V3 reads bits 5:0 as 0..63 [S0533 sim/renode/PY32_BK4819.cs#L405-L406].

BK4819 equivalent: differs (see below) ([REG_6F](../../bk4819/registers/REG_6F.md)). The BK4819 manual gives the width as bits 6:0 [S0466 p.22]; the BK4829 table says 7:0.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | AF_IN_AMPLITUDE | R | - | AF Tx/Rx Input Amplitude(dB) | DS | [S0486 p.35] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Width disagreement between 7:0 (BK4829 table), 6:0 (BK4819 table, kernel driver) and 5:0 (K5V3 emulator comment). CONFLICT (see [C034](../../conflicts.md#c034), topic "REG_6F width")

