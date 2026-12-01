---
reg: 0x26
chip: bk4819
name: Undocumented (stock init 0x13A0)
access: RW
reset: 0x33B0
documented_by_vendor: false
---

# REG_26: Undocumented word written by stock init

Reset value 0x33B0. Stock-derived init tables of several radios write 0x13A0 near the end of init; DualTachyon's firmware does not. [S0466 p.25] [S0070 docs/bk4819.md#L80]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x33B0 | no description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x13A0 | init: RT-890 (OEFW chain), RT-470X, Talkpod, A36Plus, C62 reconstruction; OneOfEleven commented block "RT-890" | MULTI | [S0225 driver/bk4819.c#L228], [S0070 docs/bk4819.md#L80], [S0195 docs/stock-firmware.md#L68], [S0108 Drivers/BK4819/bk4819.c#L151], [S0211 reconstructed/radio/bk4819.c#L180], [S0002 driver/bk4819.c#L137] |

## Notes

- No source says what the bit differences against the reset value (0x33B0 xor 0x13A0 = 0x2010) do.
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_26 = 0x13A0 next to the post-reset value 0x33B0; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
