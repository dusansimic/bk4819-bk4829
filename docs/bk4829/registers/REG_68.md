---
reg: 0x68
chip: bk4829
name: CTCSS scan result
access: R
reset: unknown
documented_by_vendor: true
---

# REG_68: CTCSS scan result

Read-only: bit 15 is the CTCSS scan busy flag (1 = busy, 0 = found), bits 12:0 hold the detected frequency word [S0486 p.34]. Per the vendor, frequency (Hz) = word / 20.64888 (13/26 MHz crystal) or word / 20.97152; a bench test on a BK4829 found that the scan detector counts at about 20.38 per Hz (88.5 Hz read as 87.3), so the vendor scale reads 1.3 % low [S0083 manual/22-tone-search-counter.md#L31], [S0084 drivers/bk4829/src/lib.rs#L666-L674]. The scan needs REG_51 = 0x0300-style setup and REG_07 = 0x0AD7 [S0084 drivers/bk4829/src/lib.rs#L540-L543].

BK4819 equivalent: differs (see below) ([REG_68](../../bk4819/registers/REG_68.md)). Same layout; the measured scale on the BK4829 is about 20.38 counts per Hz instead of the documented 20.64888 [S0466 p.22].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CTCSS_SCAN_BUSY | R | - | CTCSS Scan Indicator. 1=Busy; 0=Found. | DS | [S0486 p.34] |
| 12:0 | CTCSS_FREQ_WORD | R | - | CTCSS Frequency. Frequency(Hz) = REG_68<12:0>/20.64888 for 13M/26M XTAL and = REG_68<12:0>/ 20.97152 for 12.8M/19.2M/25.6M/38.4M XTAL | DS | [S0486 p.34] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- Convert with tenths = round(word x 10000 / 20380). SINGLE
- The 1.3 % correction was measured at 88.5 Hz only; the Rust driver asks for bench confirmation at other tones (67.0 and 250.3 Hz at least) [S0084 drivers/bk4829/src/lib.rs#L666-L672]. SINGLE
- K1 firmware still uses the vendor scale [S0005 App/driver/bk4829.c#L1569]. CONFLICT (see [C049](../../conflicts.md#c049), topic "REG_68 scale")

