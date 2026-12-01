---
reg: 0x10
chip: bk4819
name: RX AGC gain table entries (REG_10..REG_14)
access: RW
reset: 0x0038
documented_by_vendor: true
---

# REG_10..REG_14: RX AGC gain tables

Five registers form the RX AGC gain table. Each register describes one gain state (LNA-short, LNA, mixer and PGA attenuation). The AGC steps through the states by index; the vendor lists the index order from maximum to minimum gain as 3, 2, 1, 0, -1 (so REG_13 is the highest gain and REG_14 the table entry "-1" with lowest gain). All five registers use the same bit layout. [S0466 p.6-7]

| Register | Table index | Vendor default | Conf. | Sources |
|---|---|---|---|---|
| REG_10 | 0 | 0x0038 | DS | [S0466 p.6] [S0466 p.25] |
| REG_11 | 1 | 0x025A | DS | [S0466 p.7] [S0466 p.25] |
| REG_12 | 2 | 0x037B | DS | [S0466 p.7] [S0466 p.25] |
| REG_13 | 3 | 0x03DE | DS | [S0466 p.7] [S0466 p.25] |
| REG_14 | -1 | 0x0000 | DS | [S0466 p.7] [S0466 p.25] |

The 2020 list calls REG_14 "table [4]" instead of "[-1]"; same register, same default. [S0454 p.3]

## Fields (same for every register)

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:8 | LNA_SHORT | RW | see table | LNA "short" gain: 11 = 0 dB, 10 = -11 dB, 01 = -16 dB, 00 = -19 dB | CONFLICT ([C018](../../conflicts.md#c018)) | [S0466 p.6], [S0003 driver/bk4819.c#L278-L283] |
| 7:5 | LNA | RW | see table | 111 = 0 dB, 110 = -2, 101 = -4, 100 = -6, 011 = -9, 010 = -14, 001 = -19, 000 = -24 dB | DS | [S0466 p.6] |
| 4:3 | MIXER | RW | see table | 11 = 0 dB, 10 = -3, 01 = -6, 00 = -8 dB | DS | [S0466 p.7] |
| 2:0 | PGA | RW | see table | 111 = 0 dB, 110 = -3, 101 = -6, 100 = -9, 011 = -15, 010 = -21, 001 = -27, 000 = -33 dB | DS | [S0466 p.7] |
| 15:10 | (unused) | RW | 0 | not described, written as 0 | INFER | [S0003 driver/bk4819.c#L276] |

The OneOfEleven comment table lists measured LNA-short gains for codes 2, 1, 0 of -19, -24, -28 dB (read from a spectrum) and -24, -30, -33 dB (its own earlier guess) against the reference manual's -11, -16, -19 dB. See [conflicts](../../conflicts.md#c018). [S0003 driver/bk4819.c#L278-L283]

## Values used in practice

| Registers (REG_13, 12, 11, 10, 14) | Context | Conf. | Sources |
|---|---|---|---|
| 0x03BE, 0x037B, 0x027B, 0x007A, 0x0019 | default "AGC mode 0" written at init by the DualTachyon lineage (FM), the Beken reference driver, the stock RT-890 (via its open firmware), RT-470X, Talkpod, A36Plus and TD-H3 init tables and Kezii's port. Per-entry total gain in the OneOfEleven comments: -7, -24, -43, -58, -79 dB | MULTI | [S0001 driver/bk4819.c#L171-L180], [S0086 src/bk_driver.c#L71-L80], [S0070 docs/bk4819.md#L60-L64], [S0195 docs/stock-firmware.md#L66-L67], [S0108 Drivers/BK4819/bk4819.c#L131-L139], [S0003 driver/bk4819.c#L311-L321], [S0225 driver/bk4819.c#L144-L153], [S0125 fw/bk4819.c#L67-L69], [S0040 bk4819/src/registers.rs#L881-L950] |
| REG_14 = 0x0000 (REG_49 = (50<<7)\|32) | AM variant of the same table | SINGLE | [S0003 driver/bk4819.c#L315-L318] |
| REG_14 = 0x0018, REG_12 = 0x037C (rest as above) | "AGC mode 1" variant | MULTI | [S0001 driver/bk4819.c#L184-L190], [S0086 src/bk_driver.c#L83-L91] |
| REG_13 = (lna_short<<8)\|(lna<<5)\|(mixer<<3)\|pga, e.g. (3<<8)\|(5<<5)\|(3<<3)\|6 = 0x03BE | firmware-specific manual gain tables built from the fields | SINGLE | [S0002 driver/bk4819.c#L344], [S0075 src/driver/bk4819.c#L277-L331] |
| nicFW: all four entries set to one table value for fixed gain, REG_14 = 0x0019 | fixed-gain mode via `settings.gain0..3` index into a table | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L158-L171] |

The vendor reset values 0x0038/0x025A/0x037B/0x03DE/0x0000 are not what firmwares write: the init values above differ in REG_10, REG_11, REG_13 and REG_14 (REG_12 = 0x037B is the same). INFER (compare values)

## Notes

- The BK4829 K1 firmware writes 0x0318/0x033A/0x03DB/0x03DF/0x0210 into REG_10..REG_14 (BK4829 AGC; K5a covers it). [S0005 App/driver/bk4829.c#L114-L118]
- REG_49 and REG_7B/7C/7E complete the AGC set-up and are described on their own pages (K2b).
- A fixed-gain AGC (disable auto) uses REG_7E bit 15 and bits 14:12; see REG_7E.
- agrif/uvk5-rust types REG_10..REG_14 with the same field layout (PGA 2:0, MIXER 4:3, LNA 7:5, LNA_SHORT 9:8, bits 15:10 unused) and the same vendor defaults 0x0038 / 0x025A / 0x037B / 0x03DE / 0x0000; its tests build 0x007A, 0x027B, 0x037B, 0x03BE and 0x0019, the same words as the "AGC mode 0" row above. It notes that index order max to min is 3, 2, 1, 0, -1 and that REG_14 is probably index -1. Independent lineage, agrees. [S0040 bk4819/src/registers.rs#L281-L366], [S0040 bk4819/src/registers.rs#L881-L950] MULTI
- Kezii/rQuansheng types the same fields (generated from the vendor SVD, so not independent). [S0116 cross/rquansheng/src/bk4819/regs.rs#L716-L735] DS

See also (source conflicts): [C020](../../conflicts.md#c020) AGC "mode 1" register table.
