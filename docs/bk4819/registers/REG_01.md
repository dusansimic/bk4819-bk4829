---
reg: 0x01
chip: bk4819
name: Revision (read-back)
access: R
reset: unknown
documented_by_vendor: false
---

# REG_01: Revision (read-back)

Not documented by Beken (the default-value table shows "-" for REG_01). Some firmwares read it: two print it as a "revision" next to the REG_00 chip ID, and the RT-890 open firmware uses its value to decide how much to lower the AF DAC gain. [S0466 p.25] [S0002 main.c#L226] [S0079 src/bk4819.c#L236-L239] [S0225 driver/bk4819.c#L473-L495]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | REVISION (name is an implementation label) | R | unknown | Chip revision word, printed in hex; only the low three bits are interpreted by the RT-890 firmware | SINGLE | [S0002 main.c#L226], [S0225 driver/bk4819.c#L473-L495] |

## Values used in practice

| Value read | Context | Conf. | Sources |
|---|---|---|---|
| 0 or 4 | RT-890 open firmware writes the requested REG_48 gain unchanged | SINGLE | [S0225 driver/bk4819.c#L481-L484] |
| 2, 3, 6 or 7 | the same firmware subtracts 3 from REG_48 AF DAC gain (bits 3:0) when that field is above 3 (compensation for a chip variant) | SINGLE | [S0225 driver/bk4819.c#L485-L490] |

The same switch is present in the OEFW forks ([S0269 driver/bk4819.c#L662]). The RT-890 switch indicates at least revisions 0, 2, 3, 4, 6, 7 exist; this is INFER from the case labels only.

## Notes

- A different chip-presence check is used by the stock Retevis C62 firmware: after the REG_00 soft reset it reads [REG_3B](REG_3B.md) and expects 0x5880. [S0211 stock-firmware-report.md#L173-L175] SINGLE
