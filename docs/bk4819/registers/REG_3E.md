---
reg: 0x3E
chip: bk4819
name: Band-selection threshold
access: RW
reset: 0x8E6A
documented_by_vendor: true
---

# REG_3E: Band selection threshold

A single 16-bit threshold used by the chip's automatic VCO band selection: equal to the maximum VCO frequency (Hz) divided by 96 and by 640. Reset value 36458 (0x8E6A). Firmwares replace it with a board-specific value; K5-derived firmware uses 0xA037 = 41015. [S0466 p.14] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | BAND_THRESHOLD | RW | 0x8E6A | ~ VCO max frequency (Hz) / 96 / 640 | DS | [S0466 p.14], [S0454 p.6] |

Computed: 0x8E6A x 96 x 640 = 2.2399 GHz; 0xA037 x 96 x 640 = 2.5200 GHz; 0xAAAA x 96 x 640 = 2.6842 GHz. [S0466 p.14] (computed)

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xA037 (41015) | init of UV-K5 and every derivative; also RT-470X, Talkpod, A36Plus, TD-H3, RT-1000 and C62 init tables | MULTI | [S0001 driver/bk4819.c#L64], [S0002 driver/bk4819.c#L113], [S0070 docs/bk4819.md#L71], [S0195 docs/stock-firmware.md#L67], [S0108 Drivers/BK4819/bk4819.c#L143], [S0125 fw/bk4819.c#L71], [S0065 firmware/src/bk4819.c#L99], [S0211 reconstructed/radio/bk4819.c#L183] |
| 0xAAAA | Beken reference init, comment "415~650M" | SINGLE | [S0086 src/bk_driver.c#L64] |
| calibration value (default 0x8E6A or 0xAAAA per radio) | RT-890 firmware reads the threshold from its calibration area and uses 0xAAAA to select a different RF filter path | SINGLE | [S0225 driver/bk4819.c#L221, L363-L369], [S0268 driver/bk4819.c#L207, L234] |
| 0xA037 with a comment "v3 version chip must be modified" | Beken demo: marks a V3 chip requirement | SINGLE | [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L307] |
| 0x94C6 | BK4829 firmwares | SINGLE | [S0005 App/driver/bk4829.c#L182] (K5a) |

OneOfEleven's comment gives the formula "band selection threshold = VCO max frequency (Hz) / 96 / 640" next to its decimal value 41015. [S0002 driver/bk4819.c#L113]

## Notes

- The Beken demo text explicitly says V3 silicon needs this write; the V1.1 default (0x8E6A) is therefore not what working radios run. [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L307] INFER
- RT-890 firmware uses the stored value as a flag (0xAAAA) to choose a PCB RF filter path. [S0225 driver/bk4819.c#L352-L377]

See also (source conflicts): [C005](../../conflicts.md#c005) REG_3E value.
