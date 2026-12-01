---
reg: 0x40
chip: bk4819
name: RF TX deviation
access: RW
reset: 0x34D0
documented_by_vendor: true
---

# REG_40: RF TX deviation

Enables FM deviation on transmit and sets its size; one 12-bit level applies to both in-band (voice, DTMF, FSK tones) and sub-audio (CTCSS/CDCSS) modulation. Reset value is 0x34D0, i.e. enable bit set and level 0x4D0 [S0466 p.16][S0466 p.25] DS. Bits 15:13 are not described by the vendor; firmware preserves them (read-modify-write) or writes 0b011 (`3u<<12`, value 0x3000|level) [S0002 driver/bk4819.c#L451] [S0086 inc/bk_include.h#L83].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:13 | (undocumented) | RW | 0b001 | Not in vendor table. Reset value bits are 0b001 (0x34D0 = 0011 0100 1101 0000: bits 15:13 = 001, bit 12 = 1). Firmware writes either 0b011 (base 0x3000) or keeps the existing bits | INFER | [S0466 p.25], [S0086 inc/bk_include.h#L83] |
| 12 | TX_DEV_EN | RW | 1 | 1 = enable RF TX deviation, 0 = disable (carrier unmodulated) | DS | [S0466 p.16] |
| 11:0 | TX_DEV | RW | 0x4D0 | RF TX deviation tuning, 0 = minimum, 0xFFF = maximum. Not linear: one bench measurement fits deviation roughly proportional to level^2.76 | DS / SINGLE | [S0466 p.16], [S0439 docs/rt950-characteristics.md#L37] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| `(REG_40 & 0xF000) \| level` | Level written by read-modify-write, keeping the top nibble. Used for per-bandwidth FSK/MDC deviation and scrambler deviation | MULTI | [S0002 driver/bk4819.c#L2279], [S0070 docs/bk4819-regwrites.md#L160-L165] |
| 0x3000 \| level | Base 0x3000 plus level (level 0..4095) | MULTI | [S0002 driver/bk4819.c#L451], [S0086 inc/bk_include.h#L83], [S0211 reconstructed/radio/bk4819.c#L237] |
| 0x34D0 | Crystal-profile tables write it with the reset value (xtal 13 / 12.8 MHz branches etc.) | SINGLE | [S0211 reconstructed/radio/bk4819.c#L126-L141] |
| 0x4D2 low 12 bits | Stock RT-470X init: `(REG_40 & 0xF000) \| 0x4D2` | SINGLE | [S0070 docs/bk4819-regwrites.md#L162] |
| 0 | Firmware writes 0 to silence modulation (CW sidetone, tone-only paths) | SINGLE | [S0163 cecdigital.c#L457] |
| 0x3516 | Fixed init write by BK4829 K1/K5-V3 firmware (BK4829 chip) | MULTI | [S0005 App/driver/bk4829.c#L151] |
| 1050 / 850 / 750 (decimal) level | FSK deviation wide / narrow / narrower picked by an MDC1200 driver (unmeasured) | SINGLE | [S0068 docs/research/10-mdc1200-spec.md#L63] |
| 0x04EA / 0x04E0 (low 12 bits) | RT-470X custom firmware TX deviation for FM / AM and airband, written read-modify-write over the top nibble | SINGLE | [S0069 core/drivers/bk4819.c#L148-L149] |

(Decimal 1050, 850, 750 = 0x41A, 0x352, 0x2EE [S0068 docs/research/11-mdc1200-uvk5-firmwares.md#L78].)

## Notes

- Vendor TRM lists REG_40 together with the AF TX mute (REG_50<15>) as the transmit modulation controls [S0463 p.10].
- Lowering the level "zooms" the full-scale range, useful for precision digital modes; a K5 firmware write-up reports ~0.8 Hz/LSB at low levels [S0249 docs/k6-tx-waveform-and-cw-research-20261123.md#L121] SINGLE.
- The same layout holds on BK4829 [S0486 p.23]; see docs/bk4829/registers/REG_40.md.
- Related: [REG_43](REG_43.md) (TX LPF2 bandwidth and BW mode), [REG_50](REG_50.md) (TX mute).
