---
reg: 0x7C
chip: bk4819
name: RSSI table (second word)
access: RW
reset: 0x8000
documented_by_vendor: true
---

# REG_7C: RSSI table (second word)

Vendor list entry "RSSI table", reset 0x8000 [S0466 p.23][S0466 p.26] DS. No field breakdown.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | RSSI_TABLE_B | RW | 0x8000 | "RSSI table" | DS | [S0466 p.23] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x595E | Only with REG_7B = 0x318C (K5 alternative AGC preset) | MULTI | [S0001 driver/bk4819.c#L191], [S0211 reconstructed/radio/bk4819.c#L116], [S0086 src/bk_driver.c#L91] |
| 0x8000 | Reset, written in a commented-out line of the vendor demo | SINGLE | [S0086 src/bk_driver.c#L79] |

## Notes

- Related: [REG_7B](REG_7B.md).
