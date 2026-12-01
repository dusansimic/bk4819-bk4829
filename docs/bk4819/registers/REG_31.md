---
reg: 0x31
chip: bk4819
name: Feature enables (compander, VOX, scrambler)
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_31: Compander / VOX / scrambler enables

Three one-bit feature switches. Firmware changes them with read-modify-write because other bits of the register are used by other features. [S0466 p.10] [S0463 p.8, p.22]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 3 | COMPANDER_EN | RW | 0 | 1 = enable compander ([REG_28](REG_28.md)/[REG_29](REG_29.md) settings apply) | DS | [S0466 p.10], [S0463 p.8] |
| 2 | VOX_EN | RW | 0 | 1 = enable VOX detection | DS | [S0466 p.10], [S0463 p.22] |
| 1 | SCRAMBLE_EN | RW | 0 | 1 = enable scrambler (frequency inversion); scrambler frequency comes from [REG_71](REG_71.md) | DS | [S0466 p.10], [S0463 p.8] |
| 0 | (BK4829 AM select in K1 firmware) | RW | 0 | not documented for BK4819; hawk5/reborn forks set it for AM | SINGLE | [S0075 src/driver/bk4819.c#L500-L509] |

## Values used in practice

| Operation | Context | Conf. | Sources |
|---|---|---|---|
| read REG_31, set bit 2, write | enable VOX (after REG_46/REG_79/REG_7A) | MULTI | [S0001 driver/bk4819.c#L281-L289], [S0086 src/bk_driver.c#L205-L214], [S0225 driver/bk4819.c#L406-L417] |
| read, clear bit 2 | disable VOX | MULTI | [S0001 driver/bk4819.c#L408-L414], [S0086 src/bk_driver.c#L216-L221] |
| read, set bit 1 (+ REG_71 = 0x68DC + type x 0x0408 in DualTachyon / x 1032 in RT-890 / 0x891F, 0x8D27 in RT-470X) | enable scrambler | MULTI | [S0001 driver/bk4819.c#L399-L406], [S0225 driver/bk4819.c#L379-L392], [S0070 docs/bk4819.md#L266] |
| read, clear bit 1 | disable scrambler | MULTI | [S0001 driver/bk4819.c#L391-L397], [S0086 src/bk_driver.c#L198-L203] |
| read, set bit 3 / clear bit 3 | compander on / off | MULTI | [S0086 src/bk_driver.c#L224-L237], [S0002 driver/bk4819.c#L786, L829], [S0225 driver/bk4819.c#L396] |
| write 0x0000 | all three off in nicFW and TD-H3 init | MULTI | [S0235 nicfw/bk4819/bk4819.h#L31], [S0125 fw/bk4819.c#L71] |
| REG_31 & ~0x0008 | stock RT-470X/A36Plus init: compander bit cleared at end of init | MULTI | [S0070 docs/bk4819.md#L87], [S0108 Drivers/BK4819/bk4819.c#L175] |
| write 0x0004 / 0x0000 variants in the same word | nicFW: VOX 4 and expander 8 combined in a single write | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L206-L221] |

## Notes

- Scramble frequency: TRM example 3300 Hz x 10.32444 = 0x8517 (reset value of REG_71); the scrambler mixing frequency should be kept between 2.6 and 3.5 kHz. [S0463 p.8] DS
- The RT-470X stock firmware uses the scrambler bit but not VOX: VOX is done by an MCU ADC function there. [S0070 docs/bk4819.md#L272]

See also (source conflicts): [C038](../../conflicts.md#c038) Compander enable on RT-890.
