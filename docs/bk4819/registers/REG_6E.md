---
reg: 0x6E
chip: bk4819
name: AF frequency out (undocumented on BK4819)
access: R
reset: unknown
documented_by_vendor: false
---

# REG_6E: AF frequency measurement (Nout / Rout)

Not documented for BK4819. The BK4829 table gives <15:9> Nout and <8:0> Rout, with AF frequency = Nout * 25390.625 / Rout (or Nout * 25000 / Rout for 19.2/38.4 MHz crystals) [S0486 p.34-35] DS. Fagci code reads the same split on BK4819/BK4829 K5-V3 firmware; a BK4829 SSTV-RX firmware sums raw reads.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:9 | NOUT | R | - | AF frequency out, numerator count (BK4829 table) | DS | [S0486 p.34] |
| 8:0 | ROUT | R | - | AF frequency out, reference count | DS | [S0486 p.35] |

## Values used in practice

| Context | Description | Conf. | Sources |
|---|---|---|---|
| Read | `(REG_6E >> 9) & 0x7F` and `REG_6E & 0x1FF` | SINGLE | [S0076 src/driver/bk4829.c#L1247-L1250] |
| Read | Accumulated reads for SSTV tone measurement | SINGLE | [S0537 App/app/sstv_rx.c#L44] |

## Notes

- Full BK4829 description: docs/bk4829/registers/REG_6E.md. Behaviour on silicon BK4819 not confirmed by vendor (INFER).
