---
reg: 0x68
chip: bk4819
name: CTCSS scan indicator and frequency
access: R
reset: unknown
documented_by_vendor: true
---

# REG_68: CTCSS scan indicator and frequency

Result of the CTCSS scan: busy/found flag and measured tone frequency as a control word. [S0466 p.22] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CTCSS_SCAN_BUSY | R | - | 1 = busy, 0 = found | DS | [S0466 p.22], [S0463 p.37] |
| 12:0 | CTCSS_FREQ | R | - | Frequency (Hz) = value / 20.64888 for 13M/26M crystals, value / 20.97152 for 12.8M/19.2M/25.6M/38.4M crystals | DS | [S0466 p.22] |

## Formulas and practice

- Firmware converts to 0.1 Hz units with `(REG_68 & 0x1FFF) * 4843 / 10000` (13/26 MHz crystal) [S0003 driver/bk4819.c#L1501-L1505] SINGLE.
- Scan procedure: set the RX frequency and write REG_51 with sub-audio TX off and both auto-bandwidth modes disabled (0x0300), enable RX, then poll REG_69 first (CDCSS found) and then REG_68 (CTCSS) [S0001 driver/bk4819.c#L794-L804], [S0003 driver/bk4819.c#L1488-L1512] SINGLE.

## Notes

- A bench-confirmed BK4829 note says that chip reads CTCSS at about 20.38 counts per Hz, where the BK4819 constant 20.64888 gave 87.3 for an 88.5 Hz tone [S0083 manual/22-tone-search-counter.md#L31] SINGLE; see docs/bk4829/registers/REG_68.md.
- Related: [REG_07](REG_07.md), [REG_51](REG_51.md), [REG_69](REG_69.md).

See also (source conflicts): [C049](../../conflicts.md#c049) REG_68 CTCSS scan readout scale.
