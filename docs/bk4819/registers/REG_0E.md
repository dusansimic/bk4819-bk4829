---
reg: 0x0E
chip: bk4819
name: Frequency scan result (low 16 bits)
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0E: Frequency scan result, low 16 bits

Low 16 bits of the scanned frequency in 10 Hz units; see [REG_0D](REG_0D.md) for the high part and the busy flag. [S0466 p.6] [S0463 p.37]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | FREQ_LO | R | - | frequency low word; freq(Hz) = (((REG_0D & 0x7FF) << 16) + REG_0E) x 10 | DS | [S0466 p.6], [S0463 p.37] |

## Values used in practice

Read only after REG_0D bit 15 has gone low; same code as [REG_0D](REG_0D.md). [S0001 driver/bk4819.c#L753-L755] [S0086 src/bk_scan.c#L37] MULTI

## Notes

- The frequency is stored on the chip in the same representation as the tuning words [REG_38](REG_38.md)/[REG_39](REG_39.md), so a scan result can be written back as-is for tuning (nicFW does so after removing its own crystal correction). [S0235 nicfw/scan/scan.c#L366-L381] SINGLE
