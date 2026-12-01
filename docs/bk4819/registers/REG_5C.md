---
reg: 0x5C
chip: bk4819
name: FSK CRC option
access: RW
reset: 0x56F9
documented_by_vendor: true
---

# REG_5C: FSK CRC enable

Bit 6 enables the hardware CRC at the end of an FSK frame. Reset 0x56F9 (bit 6 = 1, CRC enabled) [S0466 p.21][S0466 p.26] DS. REG_56 (reset 0x1021, the CRC-CCITT polynomial value; INFER) is probably the CRC polynomial or seed; no field table exists and no implementation touches it [S0466 p.26].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6 | CRC_EN | RW | 1 | CRC option: 1 = enable, 0 = disable | DS | [S0466 p.21] |
| 15:7, 5:0 | (undocumented) | RW | 0xAD / 0x39 | Upper bits observed varied between 0x56xx/0xAAxx in firmware ("among other things we don't know yet") | SINGLE | [S0001 driver/bk4819.c#L501] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5665 | Aircopy: CRC enabled (bit 6 = 1) | MULTI | [S0001 driver/bk4819.c#L501], [S0086 src/bk_fsk.c#L26] |
| 0xAA30 | CRC disabled (bit 6 = 0), used for roger FSK | SINGLE | [S0001 driver/bk4819.c#L923] |
| 0x5625 | MDC1200: CRC disabled (bit 6 = 0) | MULTI | [S0128 driver/bk4819.c#L2103], [S0068 docs/research/11-mdc1200-uvk5-firmwares.md#L147] |
| 0xA730 | Stock RT-470X FSK TX (bit 6 = 0) | SINGLE | [S0070 docs/bk4819-regwrites.md#L232] |

## Notes

- The BK4829 table lists the same single field [S0486 p.33]. REG_56 and REG_57 have only reset values in the vendor tables [S0466 p.26][S0486 p.39]; no implementation in the corpus writes them (REG_56 matches in BK1080 code refer to a different chip).

See also (source conflicts): [C017](../../conflicts.md#c017) REG_0B[4] FSK CRC indicator polarity.
