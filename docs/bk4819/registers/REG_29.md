---
reg: 0x29
chip: bk4819
name: AF TX compressor
access: RW
reset: 0xAB40
documented_by_vendor: true
---

# REG_29: AF TX compressor (compander transmit half)

Transmit-side compressor of the compander; the receive half is [REG_28](REG_28.md). Reset 0xAB40 gives ratio 2:1, 0 dB point 0x56 and noise point 0x40. Enabled globally by [REG_31](REG_31.md) bit 3. [S0466 p.8] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:14 | COMPRESS_RATIO | RW | 0b10 | 00 = disabled, 01 = 1.333:1, 10 = 2:1, 11 = 4:1 | DS | [S0466 p.8] |
| 13:7 | COMPRESS_0DB_POINT | RW | 0x56 | compress 0 dB point (dB, 86 at reset) | DS | [S0466 p.8] |
| 6:0 | COMPRESS_NOISE_POINT | RW | 0x40 | compress noise point (dB, 64 at reset) | DS | [S0466 p.8] |

(Checked: 0xAB40 = ratio 10, (0xAB40 >> 7) & 0x7F = 0x56, 0xAB40 & 0x7F = 0x40.)

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (ratio << 14) \| (86 << 7) \| 64, ratio 2 for TX, 0 for off | OneOfEleven compander set-up | SINGLE | [S0002 driver/bk4819.c#L804-L808] |
| 0xB4CB | RT-470X stock RE, A36Plus and C62 custom firmware: TX compressor word set at the end of init (ratio 2:1, 0 dB point 0x69, noise point 0x4B, computed) | MULTI | [S0070 docs/bk4819.md#L89], [S0108 Drivers/BK4819/bk4819.c#L173], [S0157 drivers/bk4819/radio.c#L164] |
| 0xAB2A / 0xAB20 | C62 stock TX audio modes 1 / 2 | SINGLE | [S0211 reconstructed/radio/bk4819.c#L156-L160] |
| 0x2B24 / 0xAB24 | nicFW RX/TX sequence words (ratio bits 00 or 10, 0 dB 0x56, noise 0x24) | SINGLE | [S0235 nicfw/bk4819/bk4819.h#L66, L84] |
| calibration word, or 0x0000 | RT-890 open firmware | SINGLE | [S0225 driver/bk4819.c#L394-L404] |

## Notes

- On BK4829 the same register is HPF1/noise-gate control (K5a). [S0005 App/driver/bk4829.c#L188]

See also (source conflicts): [C038](../../conflicts.md#c038) Compander enable on RT-890.
