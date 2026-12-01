---
reg: 0x38
chip: bk4829
name: Frequency word, low 16 bits
access: RW
reset: 0x3A98
documented_by_vendor: true
---

# REG_38: Frequency word, low 16 bits

Low half of the RF frequency word; the frequency is ((REG_39 << 16) + REG_38) x 10 Hz [S0486 p.21]. Reset 0x3A98 (with REG_39 = 0x0271: 0x02713A98 = 40 950 936 x 10 Hz = 409.51 MHz) [S0486 p.39]. Tuning: write REG_38, then REG_39; the new frequency takes effect when REG_30 is next written (0-to-1 on bit 15 recalibrates the VCO) [S0005 App/driver/bk4829.c#L756], [S0005 App/driver/bk4829.c#L757], [S0084 drivers/bk4829/src/lib.rs#L343-L347], [S0046 openocd/fw_annotated.c#L19601].

BK4819 equivalent: same ([REG_38](../../bk4819/registers/REG_38.md)). Identical definition and reset value [S0466 p.14].

Reset value (whole word): 0x3A98 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_LO | RW | 0x3A98 | Frequency word, low 16 bits (frequency in Hz = ((REG_39 << 16) + REG_38) x 10) | DS | [S0486 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (f_Hz / 10) and 0xFFFF | Low word for a frequency f_Hz; e.g. 145.500 MHz -> 14 550 000 = 0x00DE03F0 -> REG_38 = 0x03F0, REG_39 = 0x00DE (our arithmetic) | MULTI | [S0005 App/driver/bk4829.c#L756], [S0046 openocd/fw_annotated.c#L19601], [S0084 drivers/bk4829/src/lib.rs#L343-L346] |

## Notes

- Before the frequency is written the squelch thresholds are zeroed and REG_30 receive is turned off in K1 firmware; REG_30 is re-written afterwards to make it take effect [S0005 App/driver/bk4829.c#L784]. SINGLE
- The PLL settles within 0.3 ms according to a BK4829 datasheet figure quoted in a discussion; a BK4819 reference of about 2 ms is said not to apply [S0436]. SINGLE

See also (source conflicts): [C003](../../conflicts.md#c003) Frequency word units on BK4829.
