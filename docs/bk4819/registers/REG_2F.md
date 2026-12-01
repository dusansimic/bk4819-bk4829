---
reg: 0x2F
chip: bk4819
name: Undocumented (AM-mode tweak)
access: RW
reset: 0xF49B
documented_by_vendor: false
---

# REG_2F: Undocumented word

Reset 0xF49B. Only written in hawk5 and uvk6-reborn (K5 forks that use the UV-K1 AM recipe) with 0x9890 for FM and 0x9990 for AM. [S0466 p.25] [S0075 src/driver/bk4819.c#L506-L514]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0xF49B | no description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9890 (FM) / 0x9990 (AM) | demodulator switch together with REG_31 bit 0, REG_42, REG_2A and REG_2B | SINGLE | [S0075 src/driver/bk4819.c#L500-L511], [S0129 src/drivers/bk48x9/bk4819.c#L229-L238] |

## Notes

- The pair comes from BK4829 firmware (UV-K1, PR referenced in the code); BK4819 behaviour is unverified. The BK4829 K1 init writes 0x9890 too (K5a). [S0005 App/radio.c#L1182]
