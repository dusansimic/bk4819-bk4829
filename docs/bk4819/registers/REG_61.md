---
reg: 0x61
chip: bk4819
name: SNR indicator (undocumented)
access: R
reset: unknown
documented_by_vendor: false
---

# REG_61: SNR indicator (undocumented, read-only)

Not in Beken tables for BK4819 or BK4829. Firmware reads it as a signal-to-noise meter; the byte used differs between sources.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 7:0 | SNR (variant A) | R | - | `REG_61 & 0xFF` used as SNR by fagci hawk5/k1-fw/rt880 and the kern BK4829 driver | CONFLICT ([C031](../../conflicts.md#c031)) | [S0075 src/driver/bk4819.c#L1095], [S0170 src/drivers/src/bk4829.rs#L544-L545] |
| 15:8 | SNR (variant B) | R | - | `(REG_61 >> 8) & 0xFF` used as SNR by fagci spectrum "snr_out" spec, fazotron C++, and a K6 audio doc | CONFLICT ([C031](../../conflicts.md#c031)) | [S0042 app/spectrum.c#L933], [S0078 src/driver/bk4819.hpp#L182], [S0249 docs/k6-fd6818-audio.md#L48] |

## Notes

- Conflict between variants A and B; unresolved (both are single-lineage fagci descendants plus one independent kern driver for A). See conflicts file.
- Read-only status; BK4819 firmware never writes it (a commented-out write 0x0633 appears in one library) [S0009 src/BK4819.cpp#L430].
