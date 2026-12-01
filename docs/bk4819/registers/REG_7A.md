---
reg: 0x7A
chip: bk4819
name: VOX off delay
access: RW
reset: 0x889A
documented_by_vendor: true
---

# REG_7A: VOX = 0 detection delay

Delay before VOX is declared inactive. Unit is about 128 ms per count according to the vendor tables [S0463 p.22][S0454 p.11]. Reset 0x889A [S0466 p.26] DS.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | VOX_OFF_DELAY | RW | 8 | VOX = 0 detection delay, about 128 ms per count | DS | [S0466 p.23], [S0463 p.22] |
| 11:0 | (undocumented) | RW | 0x89A | Always written 0x89A by firmware | SINGLE | [S0001 driver/bk4819.c#L286-L287], [S0086 inc/bk_include.h#L92] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x289A | K5: delay field 2 (source comment says 5 x 128 = 640 ms; the register value gives 2 x 128 = 256 ms) | CONFLICT ([C036](../../conflicts.md#c036)) | [S0001 driver/bk4819.c#L287], [S0002 driver/bk4819.c#L435] |
| 0x089A \| (n<<12) | Vendor demo, n = VOX_OUT_DELAY (5) | SINGLE | [S0086 src/bk_driver.c#L211] |

## Notes

- Related: [REG_46](REG_46.md), [REG_79](REG_79.md).
