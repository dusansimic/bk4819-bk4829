---
reg: 0x28
chip: bk4819
name: AF RX expander
access: RW
reset: 0x6B38
documented_by_vendor: true
---

# REG_28: AF RX expander (compander receive half)

Controls the receive-side expander of the compander (the transmit half is [REG_29](REG_29.md)). The expander is turned on globally with [REG_31](REG_31.md) bit 3. Ratio and two level points are set here. Reset 0x6B38 gives ratio 1:2, 0 dB point 0x56 and noise point 0x38. [S0466 p.8] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:14 | EXPANDER_RATIO | RW | 0b01 | 00 = disabled, 01 = 1:2, 10 = 1:3, 11 = 1:4 | DS | [S0466 p.8], [S0454 p.3] |
| 13:7 | EXPANDER_0DB_POINT | RW | 0x56 | expander 0 dB point (dB, 86 at reset) | DS | [S0466 p.8] |
| 6:0 | EXPANDER_NOISE_POINT | RW | 0x38 | expander noise point (dB, 56 at reset) | DS | [S0466 p.8] |

(Checked: 0x6B38 = ratio 01, (0x6B38 >> 7) & 0x7F = 0x56, 0x6B38 & 0x7F = 0x38.)

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (ratio << 14) \| (86 << 7) \| 56, ratio 1 for RX, 0 for off; REG_31 bit 3 set after | OneOfEleven compander set-up; mode names TX/RX/TX+RX | SINGLE | [S0002 driver/bk4819.c#L775-L831] |
| 0x6B38 (FM) / 0x0000 (AM) | RT-470X and Talkpod stock RX; 0x6B00 left by init, 0x6B38 set at RX start | MULTI | [S0070 docs/bk4819.md#L88], [S0195 docs/stock-firmware.md#L74-L75], [S0108 Drivers/BK4819/bk4819.c#L163] |
| value from calibration (stored word), or 0x0000 to switch off | RT-890 open firmware compander enable/disable (REG_31 bit 3 cleared first) | SINGLE | [S0225 driver/bk4819.c#L394-L404] |
| 0x2B38 + (expander << 14) | nicFW: only the ratio bits change, rest of the word fixed | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L222-L224] |

## Notes

- The BK4829 differs: there REG_28 is an RX AF noise-gate word, not an expander table (see the BK4829 diff page). [S0005 App/driver/bk4829.c#L187] (K5a)
- The stock Retevis C62 and TD-H3 firmwares also write 0x6B00/0x6B38. [S0211 reconstructed/radio/bk4819.c#L186] [S0125 fw/bk4819.c#L172]

See also (source conflicts): [C038](../../conflicts.md#c038) Compander enable on RT-890.
