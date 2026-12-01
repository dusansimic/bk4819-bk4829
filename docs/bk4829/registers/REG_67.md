---
reg: 0x67
chip: bk4829
name: RSSI
access: R
reset: unknown
documented_by_vendor: true
---

# REG_67: RSSI

Read-only: bits 8:0 hold the RSSI, 0.5 dB per step; RSSI (dBm) is about REG_67[8:0] / 2 - 160 [S0486 p.34]. Read after the AGC has settled; one scanner discards the first reading after a retune [S0237 docs/bk4829-upstream-evidence.md#L22].

BK4819 equivalent: same ([REG_67](../../bk4819/registers/REG_67.md)). Identical definition [S0466 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 8:0 | RSSI | R | - | RSSI in 0.5 dB steps; RSSI (dBm) is about REG_67[8:0] / 2 - 160 | DS | [S0486 p.34] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Read by K1, UV-K10 Pro and a Rust driver [S0005 App/driver/bk4829.c#L1514], [S0129 src/drivers/bk48x9/common.c#L184], [S0084 drivers/bk4829/src/lib.rs#L453-L460]. MULTI

See also (source conflicts): [C042](../../conflicts.md#c042) RSSI to dBm offset; [C063](../../conflicts.md#c063) RSSI register on RT-950 Pro (S0096).
