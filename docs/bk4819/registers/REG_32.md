---
reg: 0x32
chip: bk4819
name: Frequency scan control
access: RW
reset: 0x0244
documented_by_vendor: true
---

# REG_32: Frequency scan (on-chip frequency counter) control

Starts the built-in frequency counter that measures the RF frequency present on LNAIN and selects its measuring time. The result is read from [REG_0D](REG_0D.md)/[REG_0E](REG_0E.md). Reset 0x0244: bits other than the two documented fields are not described, and firmwares keep them at this value. [S0466 p.10] [S0463 p.37] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:14 | SCAN_TIME | RW | 0b00 | measuring time: 00 = 0.2 s, 01 = 0.4 s, 10 = 0.8 s, 11 = 1.6 s | DS | [S0466 p.10], [S0463 p.37] |
| 0 | SCAN_EN | RW | 0 | 1 = start/enable frequency scan, 0 = stop | DS | [S0466 p.10], [S0463 p.37] |
| 13:1 | (undocumented) | RW | 0x0244 & mask | reset bits set: 9, 6, 2 | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0245 start / 0x0244 stop | DualTachyon lineage, Beken reference driver (`REG_32 = 0x0244` constant, `\| 1` to start) | MULTI | [S0001 driver/bk4819.c#L781-L789], [S0086 src/bk_scan.c#L21, L39], [S0086 inc/bk_include.h#L81] |
| 0x0245 \| (time << 14) | fagci/hawk5/OpenAI-style variants with a selectable measuring time | SINGLE | [S0075 src/driver/bk4819.c#L1120], [S0076 src/driver/bk4829.c#L1156] |
| 0x8245 start / 0x8244 stop | RT-470X stock, Talkpod: time = 0.8 s | MULTI | [S0070 docs/bk4819.md#L239, L243], [S0195 drivers/bk4819.c#L357-L359] |
| 0x0B01 start / 0x0000 stop, 200 ms wait after start | RT-890 open firmware (other undocumented bits 11, 9, 8 set, no bit 6/2) | SINGLE | [S0225 driver/bk4819.c#L603-L612] |
| 0x4001 start (time 0.4 s) and restore previous value without bit 0 | nicFW frequency counter | SINGLE | [S0235 nicfw/scan/scan.c#L355-L356, L384] |

## Notes

- Procedure (Beken): set bit 0, wait ~200 ms, poll REG_0D bit 15 until it reads 0, read REG_0E, write REG_32 back to the base value (clearing bit 0). [S0086 src/bk_scan.c#L19-L45] SINGLE
- Required input level on LNAIN is above about -40 dBm. [S0463 p.37] DS
- The base value differs between lineages in the undocumented bits (0x0244 / 0x0000 / 0x0B00): no source explains the difference; the chip tolerates all three. INFER

See also (source conflicts): [C022](../../conflicts.md#c022) REG_32 undocumented base bits.
