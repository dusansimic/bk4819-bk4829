---
reg: 0x6E
chip: bk4829
name: AF frequency counter
access: R
reset: unknown
documented_by_vendor: true
---

# REG_6E: AF frequency counter

Read-only: bits 15:9 hold Nout and bits 8:0 hold Rout; the AF frequency is Nout x 25390.625 / Rout Hz, or Nout x 25000 / Rout for 19.2 / 38.4 MHz crystals [S0486 p.34-35].

BK4819 equivalent: no equivalent ([REG_6E](../../bk4819/registers/REG_6E.md)). Not in the BK4819 register manual.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:9 | AF_FREQ_NOUT | R | - | AF Freq Out, Nout. Freq=Nout*25390.625/Rout Or Freq=Nout*25000/Rout for 19.2M/38.4M | DS | [S0486 p.34] |
| 8:0 | AF_FREQ_ROUT | R | - | AF Freq Out, Rout. Freq=Nout*25390.625/Rout Or Freq=Nout*25000/Rout for 19.2M/38.4M | DS | [S0486 p.35] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- No examined firmware reads this register. SINGLE

