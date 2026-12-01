---
reg: 0x1E
chip: bk4819
name: Undocumented RF trim word
access: RW
reset: 0x4C58
documented_by_vendor: true
---

# REG_1E: Undocumented RF word

Listed only in the default-value table: V1.1 gives 0x4C58 (the 2021 V3 list gives 0x4C51; V1.1's revision history says the REG_1E and REG_1F defaults were corrected). Stock-derived init tables of several radios write 0x4C58 to it during init; the DualTachyon lineage never writes it. [S0466 p.26] [S0466 p.27] [S0471 p.16]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x4C58 | no field description | DS | [S0466 p.26] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4C58 | init tables of stock-derived firmware/RE for RT-890, RT-470X, Talkpod, A36Plus, TD-H3, RT-1000 and C62; also written by hawk5 | MULTI | [S0225 driver/bk4819.c#L219], [S0070 docs/bk4819.md#L69], [S0195 docs/stock-firmware.md#L67], [S0108 Drivers/BK4819/bk4819.c#L141], [S0125 fw/bk4819.c#L71], [S0065 firmware/src/bk4819.c#L97], [S0211 reconstructed/radio/bk4819.c#L174], [S0075 src/driver/bk4819.c#L1218] |

## Notes

- Same value in the BK4829 K1 firmware init. [S0005 App/driver/bk4829.c#L180] (K5a)
- Conflict between the two vendor default tables: see [conflicts](../../conflicts.md#c052) (REG_1E/REG_1F defaults).
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_1E = 0x4C58 next to the post-reset value 0x4C51; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
