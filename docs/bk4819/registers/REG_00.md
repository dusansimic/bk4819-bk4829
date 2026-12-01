---
reg: 0x00
chip: bk4819
name: Soft reset / chip ID
access: RW
reset: 0x4819
documented_by_vendor: true
---

# REG_00: Soft reset / chip ID

Bit 15 is a soft-reset control: write 1 to reset, write 0 for normal operation. The reset value of the whole register is listed as 0x4819 and implementations use that value as a "chip present" check after reset. Every implementation resets the chip by writing 0x8000 and then 0x0000. [S0466 p.4] [S0466 p.25] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | SOFT_RESET | RW | 0 | 1 = reset, 0 = normal | DS | [S0466 p.4], [S0454 p.1], [S0471 p.3] |
| 14:0 | (undocumented) | R | 0x4819 (whole register) | Not described. The whole-register reset value 0x4819 reads back as a chip ID in at least one driver | DS | [S0466 p.25], [S0079 info/legacy/bk4819/main.c#L370-L376] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x8000 then 0x0000 | first two writes of every initialisation sequence (reset asserted, then released) | MULTI | [S0001 driver/bk4819.c#L39-L40], [S0086 src/bk_driver.c#L29-L30], [S0235 nicfw/bk4819/bk4819.h#L12-L13], [S0225 driver/bk4819.c#L213-L214], [S0040 bk4819/src/lib.rs#L237-L250], [S0070 docs/bk4819.md#L57-L58] |
| read == 0x4819 | chip-presence / ID check after init (prints "OK"/"??") | SINGLE | [S0079 info/legacy/bk4819/main.c#L370-L376], [S0079 src/main.c#L1790] |
| 0x8000, then delay, then 0x0000 | reset with a pause between the two writes: 2 ms (Talkpod), 10 ms (RT-1000), 50 ms (TD-H3 stock table) | SINGLE | [S0195 drivers/bk4819.c#L98-L100], [S0065 firmware/src/bk4819.c#L89-L91], [S0125 fw/bk4819.c#L87-L89] |

## Notes

- No source documents any other bit of REG_00. The default-value table lists 0x4819 for REG_00 in V1.1 and in the 2021 V3 list. [S0466 p.25] [S0471 p.16] DS
- The DualTachyon-lineage drivers add no delay between the two reset writes; the 5 ms-class delays seen elsewhere are chip-settling choices of the particular firmware, not vendor requirements. See [init sequences](../sequences/init.md).
- After reset the TRM says the chip performs internal power-up and default setup by itself; the host then writes its own parameters. [S0463 p.7] DS
- Companion: [REG_01](REG_01.md) (revision read-back), [REG_37](REG_37.md) (power-up control written right after reset).
