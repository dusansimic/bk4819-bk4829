---
reg: 0x4A
chip: bk4819
name: AGC/AM timing (undocumented)
access: RW
reset: 0x5450
documented_by_vendor: false
---

# REG_4A: Undocumented (AGC/AM timing)

Not in the vendor field tables; reset 0x5450 [S0466 p.25] DS (BK4829 reset 0x5448 [S0486 p.38] DS). Firmware writes it when switching demodulation mode and for BK4829 AGC set-up.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x5450 | Observed variants differ in bits 6:0 only (0x5448 AM / 0x5450 FM on stock C62, 0x5430 on BK4829 firmware, optionally ORed with 0x7F or 46 for the fagci SSB/AM/FM variants) | SINGLE | [S0211 reconstructed/radio/bk4819.c#L408-L417], [S0076 src/driver/bk4829.c#L643] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5450 | Stock C62, FM | SINGLE | [S0211 reconstructed/radio/bk4819.c#L417] |
| 0x5448 | Stock C62, AM | SINGLE | [S0211 reconstructed/radio/bk4819.c#L408] |
| 0x5430 | BK4829 init write by K1 / K5-V3 firmware | MULTI | [S0005 App/driver/bk4829.c#L195], [S0096 include/drivers/bk4829.h#L131] |
| 0x5430 \| 0x7F (SSB/AM) or \| 46 (FM) | fagci BK4829 per-modulation write | SINGLE | [S0076 src/driver/bk4829.c#L643] |

## Notes

- Writes to REG_06 whose value contains `0x4A << 7` (an indexed write loop in AGC set-up code) are accesses to REG_06, not to REG_4A [S0003 driver/bk4819.c#L265] [S0086 src/bk_driver.c#L94] SINGLE.
