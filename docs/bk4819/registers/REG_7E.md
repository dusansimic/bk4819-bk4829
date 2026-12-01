---
reg: 0x7E
chip: bk4819
name: AGC fix mode/index and DC filter bandwidths
access: RW
reset: 0x302E
documented_by_vendor: true
---

# REG_7E: AGC fix mode, AGC fix index, DC filter bandwidths

Selects automatic or fixed RX AGC gain, the fixed gain index, and DC-blocking filter bandwidths for TX (MIC in) and RX (IF in). Reset 0x302E [S0466 p.26] DS. The register also contains read-back status used by firmware (AGC state), which the vendor does not describe.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | AGC_FIX_MODE | RW | 0 | 1 = fixed gain (use index), 0 = automatic | DS | [S0466 p.23], [S0454 p.11] |
| 14:12 | AGC_FIX_INDEX | RW | 0b011 | Fixed gain index: 011 = max, then 010, 001, 000, 111, 110, 101, 100 = min. As signed index: 3,2,1,0,-1,-2,-3,-4 (selects gain table REG_10..REG_13 for 0..3, REG_14 for -1) | DS | [S0466 p.23-24], [S0545 driver/bk4819.c#L272-L288], [S0003 driver/bk4819.c#L351] |
| 5:3 | DC_BW_TX | RW | 0b101 | DC filter bandwidth for TX (MIC in); 000 = bypass | DS | [S0466 p.24] |
| 2:0 | DC_BW_RX | RW | 0b110 | DC filter bandwidth for RX (IF in); 000 = bypass | DS | [S0466 p.24] |
| 11:6 (or 11:5) | AGC_SIG | R | - | Not documented: instantaneous AGC signal strength used by firmware debug displays. egzumer reads 7 bits <11:5>; fagci reads 6 bits <11:6> | CONFLICT ([C037](../../conflicts.md#c037)) | [S0003 driver/bk4819.c#L340-L350], [S0075 src/driver/bk4819.c#L1085-L1087] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x302E | Default; written after leaving bypass/digital mode and at init | MULTI | [S0001 driver/bk4819.c#L522], [S0086 src/bk_driver.c#L248], [S0002 driver/bk4819.c#L299], [S0040 bk4819/src/registers.rs#L1112-L1125] |
| (reg & ~(1<<15) & ~(7<<12)) \| (!enable << 15) \| (3<<12) | Switch AGC auto/fixed: fixed mode at index 3 (max gain) | MULTI | [S0003 driver/bk4819.c#L245-L252], [S0009 src/BK4819.cpp#L719-L721] |
| (reg & ~(1<<15) & ~(7<<12)) \| (1<<15) \| (code<<12) | Fixed-index write: indexes 0..3 map directly, -1..-4 map to 7..4 | SINGLE | [S0545 driver/bk4819.c#L285-L288] |
| REG_7E & 0xFFC7 | Digital/DMR bypass: clear DC filter TX bandwidth (5:3 = 000) | MULTI | [S0463 p.41], [S0027 p.34], [S0086 src/bk_driver.c#L242] |
| (reg & ~(7<<3)) \| (5<<3) | Restore TX DC filter bandwidth 5 on bypass exit | SINGLE | [S0003 driver/bk4819.c#L1118-L1121] |
| 0x303E | BK4829 K1 / K5-V3 init (DC TX filter 7) | MULTI | [S0005 App/driver/bk4829.c#L193], [S0076 src/driver/bk4829.c#L387] |
| (reg & ~(7<<3) & ~7) | Disable both DC filters (fagci) | SINGLE | [S0075 src/driver/bk4819.c#L894] |

## Notes

- AGC current gain can be derived as the sum of the four stage attenuations from the gain table selected by the fix index (stage tables are in the REG_10..14 pages) [S0003 driver/bk4819.c#L351-L360] SINGLE.
- Bits 11:5 overlap vendor DC bit 5; fagci's 6-bit read at 11:6 avoids that overlap (INFER).
- BK4829 table is identical for this register [S0486 p.37].
- Related: [REG_49](REG_49.md), [REG_7B](REG_7B.md), [REG_47](REG_47.md) (bypass).
- agrif/uvk5-rust types AGC_MODE[15] (0 = auto), signed AGC_INDEX[14:12] (reset 0b011; with index -1 giving 0x702E), TX DC filter width [5:3] (reset 0b101) and RX DC filter width [2:0] (reset 0b110); whole-register reset 0x302E. Independent lineage, agrees with the vendor table and the -1 -> code 7 encoding above. [S0040 bk4819/src/registers.rs#L752-L806], [S0040 bk4819/src/registers.rs#L1112-L1125] MULTI
- Kezii/rQuansheng types the same fields from the vendor SVD (not independent). [S0116 cross/rquansheng/src/bk4819/regs.rs#L1770-L1787] DS
