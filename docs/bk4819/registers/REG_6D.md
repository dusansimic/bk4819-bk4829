---
reg: 0x6D
chip: bk4819
name: AFC frequency offset indicator (undocumented)
access: R
reset: unknown
documented_by_vendor: false
---

# REG_6D: AFC frequency-offset readout (undocumented, read-only)

Not in the Beken tables (only a blank default entry [S0466 p.25]). Several firmwares read it as the signed current AFC correction in the FM demodulator. The conversion to Hz differs, so it should be treated as an uncalibrated indicator.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | AFC_OFFSET | R | - | Signed 16-bit AFC correction indicator; do not accumulate, it already represents the full offset | SINGLE | [S0042 afc.c#L1-L6], [S0170 src/drivers/src/bk4829.rs#L582-L584] |

## Scale factors in use

| Conversion | Where | Conf. | Sources |
|---|---|---|---|
| Hz = raw * 5 / 6 | fagci k1-fw, rt880 | SINGLE | [S0076 src/driver/bk4829.c#L1256], [S0080 src/driver/bk4819.cpp#L601] |
| Hz = raw * 10 / 3 | fagci hawk5 | CONFLICT ([C033](../../conflicts.md#c033)) | [S0075 src/driver/bk4819.c#L1090-L1092] |
| Hz = raw * 1000 / 291 | Robzyl/igimalek UI | CONFLICT ([C033](../../conflicts.md#c033)) | [S0100 ui/main.c#L190] |
| Hz = raw * (50 or 25) / 11 by bandwidth | PUNKTRACKER | CONFLICT ([C033](../../conflicts.md#c033)) | [S0042 driver/bk4819.c#L795-L801] |

## Notes

- Range/behaviour of the AFC is controlled by [REG_73](REG_73.md). No implementation independent of the fagci/K5 lineage confirms any of the scale factors; unresolved (see conflicts).
