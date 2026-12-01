---
reg: 0x2C
chip: bk4819
name: Undocumented (stock init 0x5705)
access: RW
reset: 0x5B05
documented_by_vendor: false
---

# REG_2C: Undocumented word written by stock init

Reset value 0x5B05 (default table). Stock-derived init tables of several radios write 0x5705 at init; the DualTachyon lineage does not. [S0466 p.25] [S0070 docs/bk4819.md#L76]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x5B05 | no description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5705 | init: RT-890 (OEFW chain), RT-470X, Talkpod, A36Plus, C62 reconstruction | MULTI | [S0225 driver/bk4819.c#L225], [S0070 docs/bk4819.md#L76], [S0195 docs/stock-firmware.md#L68], [S0108 Drivers/BK4819/bk4819.c#L148], [S0211 reconstructed/radio/bk4819.c#L188] |

## Notes

- BK4829 firmware writes 0x1822 here (K5a). [S0005 App/driver/bk4829.c#L190]
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_2C = 0x5705 next to the post-reset value 0x5B05; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
