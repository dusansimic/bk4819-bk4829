---
reg: 0x2A
chip: bk4819
name: Undocumented tuning word (stock init, AM tweak)
access: RW
reset: 0x4711
documented_by_vendor: false
---

# REG_2A: Undocumented tuning word

Reset 0x4711 per the default table; not otherwise documented. Stock-derived init tables write two different values during init; Quansheng K1/hawk5-derived AM modes write two further values. [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0x4711 | no description (one source calls its AM variants "noise gate time constants") | DS | [S0466 p.25], [S0075 src/driver/bk4819.c#L505] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4F18 | RT-890 stock-derived init (also OneOfEleven's commented "RT-890" block, C62 reconstruction second write) | MULTI | [S0225 driver/bk4819.c#L223], [S0002 driver/bk4819.c#L133], [S0211 reconstructed/radio/bk4819.c#L185] |
| 0x7FFF | RT-470X, Talkpod, A36Plus and C62 init tables | MULTI | [S0070 docs/bk4819.md#L73], [S0195 docs/stock-firmware.md#L67], [S0108 Drivers/BK4819/bk4819.c#L145], [S0211 reconstructed/radio/bk4819.c#L182] |
| 0x7400 (FM) / 0x7434 (AM) | AM/FM mode switch from a UV-K1 pull request, re-used by hawk5 and uvk6-reborn | SINGLE | [S0075 src/driver/bk4819.c#L506-L511], [S0129 src/drivers/bk48x9/bk4819.c#L235] |

## Notes

- The AM pair belongs to the BK4829 UV-K1 firmware lineage (PR linked from the code). [S0075 src/driver/bk4819.c#L500] See K5a for BK4829.
- A forum post from the RT-890 stock-firmware analysis lists the init write REG_2A = 0x4F18 next to the post-reset value 0x4711; the reset value agrees with the vendor default table. [S0332] SINGLE (agrees with the reset value of the vendor table)
