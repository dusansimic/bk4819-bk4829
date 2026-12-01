---
reg: 0x38
chip: bk4819
name: RF frequency, low word
access: RW
reset: 0x3A98
documented_by_vendor: true
---

# REG_38: RF frequency word, low 16 bits

Frequency = ((REG_39 << 16) + REG_38) x 10 Hz. The same pair is used for RX and TX; the new frequency takes effect through the PLL when written (in RX mode a VCO re-calibration is re-triggered through [REG_30](REG_30.md) bit 15 for a clean re-lock). Reset values REG_38 = 0x3A98, REG_39 = 0x0271 give 409.75 MHz (the TRM's example frequency). [S0466 p.14] [S0463 p.28] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_LO | RW | 0x3A98 | low 16 bits of the frequency in 10 Hz units | DS | [S0466 p.14], [S0463 p.28] |

Worked example from the TRM: 409.75 MHz -> 40 975 000 -> REG_39 = (40975000 >> 16) & 0xFFFF, REG_38 = 40975000 & 0xFFFF. Reset check: (0x0271 << 16) + 0x3A98 = 40 975 000. [S0463 p.28] (computed)

## Values used in practice

| Procedure | Conf. | Sources |
|---|---|---|
| write REG_38 = f & 0xFFFF first, REG_39 = f >> 16 second (f in 10 Hz units) | MULTI | [S0001 driver/bk4819.c#L321-L325], [S0086 src/bk_driver.c#L130-L135], [S0225 driver/bk4819.c#L298-L299], [S0070 docs/bk4819-regwrites.md], [S0195 drivers/bk4819.c#L225-L226] |
| write REG_39 first, then REG_38 | nicFW, TD-H3 stock table, airband ESP32 firmware (hi word listed first), nicAI950 | MULTI | [S0235 nicfw/bk4819/bk4819.c#L136-L137], [S0125 fw/bk4819.c#L99-L100], [S0144 firmware/main/airband_bk4819.c#L90-L93], [S0147 Source/radio.c#L271-L272] |
| frequency pre-corrected before writing: RT-890 open firmware writes (f - 32768) + band offset | band-dependent offset, crystal/IF compensation | SINGLE | [S0225 driver/bk4819.c#L294-L300] |
| f + ((f >> 17) x xtal671) >> 9, and +1000 when f is a multiple of 2 600 000 | nicFW crystal-error and spur-avoidance correction | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L131-L138] |
| f' = f -/+ f x trim[idx] / 10^7, trim steps 0.5 ppm | RT-470X stock calibration-based trim | SINGLE | [S0070 docs/bk4819.md#L145-L158] |
| REG_38/39 read-back of the scan result uses the same unit | see [REG_0D](REG_0D.md) | MULTI | [S0001 driver/bk4819.c#L746-L759] |

## Notes

- The chip selects VCO band and front-end by itself from the frequency; the RT-470X stock sets no band registers (other than the constant [REG_3E](REG_3E.md)). [S0070 docs/bk4819.md#L157-L158] SINGLE
- The RT-470X notes give the chip's tuning range as 18-660 and 840-1300 MHz. [S0070 docs/bk4819.md#L159] SINGLE
- TX and RX use the same register; no separate "TX frequency" register exists. DualTachyon writes TX frequency with the same function. [S0001 driver/bk4819.c#L321-L325] SINGLE
