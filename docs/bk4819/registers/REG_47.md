---
reg: 0x47
chip: bk4819
name: AF output selection
access: RW
reset: 0x6140
documented_by_vendor: true
---

# REG_47: AF output selection

Selects what drives the AF DAC/speaker path, inverts AF output, and can bypass all TX audio filters. Reset 0x6140 [S0466 p.25] DS. Only a few output codes are documented; many more are used by firmware.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 13 | AF_INVERT | RW | 1 | AF output inverse mode: 1 = inverse | DS | [S0466 p.17] |
| 11:8 | AF_OUT_SEL | RW | 0x1 | AF output selection: 0x0 mute, 0x1 normal AF out, 0x2 tone out for RX (enable Tone1 first), 0x3 beep out for TX (enable Tone1 first and set REG_03<9> = 1), 0x6 CTCSS/CDCSS out for RX test, 0x8 FSK out for RX test, others reserved | DS | [S0466 p.17] |
| 0 | AF_TX_FILTER_BYPASS | RW | 0 | 1 = bypass all AF TX filters | DS | [S0466 p.18] |
| 15:14, 12, 7:1 | (undocumented) | RW | 0b01, 0, 0x20 | Firmware keeps 0x6040 as base: bits 14:13 = 0b11, bit 6 = 1 (reset also has bit 8) | SINGLE | [S0001 driver/bk4819.c#L343] |

## AF_OUT_SEL codes seen in firmware (beyond the vendor list)

| Code | Name | Use | Conf. | Sources |
|---|---|---|---|---|
| 0 | mute | speaker off | DS | [S0466 p.17] |
| 1 | normal FM audio | | DS | [S0466 p.17] |
| 2 | tone (alarm) | RX tone out | DS | [S0001 driver/bk4819.h#L27] |
| 3 | beep | TX beep, local loopback | DS | [S0001 driver/bk4819.h#L28] |
| 4 | RAW (SSB without IF filter) | fagci modulation set | SINGLE | [S0075 src/driver/bk4819.h#L27] |
| 5 | USB | | SINGLE | [S0075 src/driver/bk4819.h#L28] |
| 6 | CTCSS/CDCSS out | | DS | [S0001 driver/bk4819.h#L29] |
| 7 | AM | AM audio (stock C62 writes 0x6740) | MULTI | [S0001 driver/bk4819.h#L30], [S0211 reconstructed/radio/bk4819.c#L406] |
| 8 | FSK out test | | DS | [S0001 driver/bk4819.h#L31] |
| 9 | discriminator bypass (FM without filter) | digital/DMR path: with REG_47<1>=1 (gain) and <0>=1 (TX), REG_7E<5:3>=0 | MULTI | [S0463 p.41], [S0086 src/bk_driver.c#L241], [S0075 src/driver/bk4819.h#L33] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6040 \| (code<<8) | Standard SetAF write in the K5 family and stock | MULTI | [S0001 driver/bk4819.c#L343], [S0086 inc/bk_include.h#L85], [S0211 reconstructed/radio/bk4819.c#L221] |
| (6<<12) \| (code<<8) \| (1<<6) | Same value, egzumer notation | SINGLE | [S0003 driver/bk4819.c#L783] |
| 0x6042 \| (code<<8) | BK4829 K1 / K5-V3 firmware and stock BK4819 C62 (bit 1 set) | MULTI | [S0005 App/driver/bk4829.c#L845], [S0211 reconstructed/radio/bk4819.c#L221] |
| 0x6140 | FM AF with stock C62 ("AF = FM"), equals reset value | SINGLE | [S0211 reconstructed/radio/bk4819.c#L415] |
| REG_47 \| 9<<8 \| 3 | Digital walkie-talkie "bypass all audio filters" (RX code 9, bit 1 gain, bit 0 TX bypass) | MULTI | [S0463 p.41], [S0027 p.34], [S0086 src/bk_driver.c#L241] |

## Notes

- Bit 1 is described in the vendor reference code only as "gain" for the bypass mode ("[1]=1 for gain") [S0463 p.41] SINGLE.
- AF-out code 9 is used by radiosonde and packet-radio apps on BK4829 to read the raw discriminator [S0005 App/apps/afscope/README.md#L71] SINGLE.
- Related: [REG_48](REG_48.md) (volume), [REG_7E](REG_7E.md) (DC filter in bypass), [REG_2B](REG_2B.md) (AF filters).

See also (source conflicts): [C025](../../conflicts.md#c025) REG_47 AF route 4 / 5 labels.
