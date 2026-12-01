---
reg: 0x3B
chip: bk4819
name: Crystal frequency, low 16 bits (trim)
access: RW
reset: 0x5880
documented_by_vendor: true
---

# REG_3B: Crystal frequency word, low 16 bits

Low 16 bits of the reference crystal frequency in units of 5 Hz. With [REG_3C](REG_3C.md)[15:8] as the high 8 bits the 24-bit value is crystal_Hz / 5. The reset pair 0x4F / 0x5880 = 0x4F5880 = 5 200 000 -> 26 MHz. Quansheng firmware uses this register as the crystal trim: a calibration value (-1000..+1000) is added to the base 22656 (= 0x5880) at start-up. [S0466 p.14] [S0001 board.c#L744-L752]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | XTAL_FREQ_LO | RW | 0x5880 | crystal frequency low 16 bits, 5 Hz per LSB | DS | [S0466 p.14], [S0454 p.5] |

Check: 0x4F5880 x 5 Hz = 26 000 000 Hz. (computed, matches REG_3C mode field "26 MHz") [S0466 p.14]

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 22656 + trim, trim = calibration value in [-1000, +1000] else 0 | start-up trim of the UV-K5 crystal (also its EEPROM-calibration layout) | MULTI | [S0001 board.c#L744-L752], [S0003 settings.c#L326-L332], [S0004 settings.c#L451-L452], [S0068 docs/research/03-v1-family-anatomy.md#L695-L701] |
| 0xAC40 / 0x9800 / 0x1000 / 0x2000 / 0x3000 | crystal selection table for 13, 19.2, 12.8, 25.6, 38.4 MHz (written with REG_3C, REG_3D, REG_40, REG_41 as listed on [REG_3C](REG_3C.md)) | MULTI | [S0086 src/bk_driver.c#L548-L592], [S0211 reconstructed/radio/bk4819.c#L121-L147] |
| chip probe: read 0x5880 after the soft reset | Retevis C62 stock refuses to boot the radio if REG_3B differs | SINGLE | [S0211 stock-firmware-report.md#L173-L175] |
| host-writable via serial command (xtal frequency low word) | stock Quansheng protocol command 0x051F writes REG_3B (lock mode only) | SINGLE | [S0198 firmwares/build/docs/communication.md#L80] |

## Notes

- Crystal trim step: 5 Hz at the crystal reference; the effect on RF is a relative shift of (5 Hz / 26 MHz) = 0.19 ppm per LSB. (computed)
- The stock C62 firmware does not use REG_3B for trimming; it adds a signed ppb offset to the tuning frequency in software instead. [S0211 stock-vs-openrtx.md#L244-L252] SINGLE
- RT-890 and nicFW apply the correction on the frequency word instead of the crystal register ([REG_38](REG_38.md)). [S0235 nicfw/bk4819/bk4819.c#L135] SINGLE
