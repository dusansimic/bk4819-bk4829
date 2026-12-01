---
reg: 0x5D
chip: bk4819
name: FSK data length
access: RW
reset: 0x0F00
documented_by_vendor: true
---

# REG_5D: FSK data length

Number of data bytes in the frame, stored as length minus one. 11 bits in total: low 8 in <15:8>, high 3 in <7:5>. Reset 0x0F00 = 16 bytes [S0466 p.21][S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | LEN_LO | RW | 0x0F | FSK data length (bytes) low 8 bits; example: 0xF means 16 bytes | DS | [S0466 p.21] |
| 7:5 | LEN_HI | RW | 0 | FSK data length high 3 bits (11 bits total on BK4819 V3). The V3 lists label the 11-bit total as BK4819 v3 only; V1.1 and the TRM drop that note | DS | [S0466 p.21], [S0454 p.10], [S0463 p.19] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4700 | Aircopy: 72-byte frame (value 0x47 = 71, plus one) | MULTI | [S0001 driver/bk4819.c#L502], [S0086 src/bk4819_ll.c#L674] |
| 0x0D00 | Roger FSK: 14 bytes (7 words; source comment says 13 bytes) | SINGLE | [S0001 driver/bk4819.c#L918] |
| (size-1)<<8 | Computed from size (MDC1200 TX, vendor demo (FSK_LEN*2-1)<<8, messenger) | MULTI | [S0128 driver/bk4819.c#L2073], [S0086 src/bk_fsk.c#L27] |
| 0x1B00 | Stock RT-470X FSK TX: 28 bytes | SINGLE | [S0070 docs/bk4819-regwrites.md#L235] |
| 0x3600 | MDC1200 RX: 55 bytes | SINGLE | [S0128 driver/bk4819.c#L2284] |

## Notes

- The interpretation "length = register value + 1 byte" follows the vendor example (0xF = 16 bytes) and the aircopy comment [S0466 p.21] [S0001 driver/bk4819.c#L502]. INFER for the high-3-bit extension.
- Frame total count: preamble (1..16) + sync (2 or 4) + data + optional CRC (2 bytes) [S0463 p.17].

See also (source conflicts): [C030](../../conflicts.md#c030) REG_5D length convention (N or N-1); [C059](../../conflicts.md#c059) Hermes (S0169) and Ferrite (S0084) internal arithmetic errors.
