---
reg: 0x0A
chip: bk4819
name: GPIO input state
access: R
reset: unknown
documented_by_vendor: true
---

# REG_0A: GPIO input indicator

Read-only level of the seven GPIO pins (1 = high). A pin must have its output disabled in [REG_33](REG_33.md) to be read as an input. Pin GPIOn is bit (6 - n): GPIO0 (pin 28) is bit 6 and GPIO6 (pin 2) is bit 0. The 2021 V3 register list and a Beken-style STM32 demo agree on this; the V1.1 register table and the TRM label the same bits the other way round (bit n = GPIOn). [S0471 p.3-4] [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L258-L274] [S0466 p.5] [S0463 p.33]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6 | GPIO0_IN | R | - | GPIO0 (PIN28) input level. V1.1/TRM call this bit "GPIO6" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.3], [S0466 p.5], [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L270] |
| 5 | GPIO1_IN | R | - | GPIO1 (PIN29) input level (V1.1: "GPIO5") | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.4], [S0466 p.5] |
| 4 | GPIO2_IN | R | - | GPIO2 (PIN30) input level (V1.1: "GPIO4") | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.4], [S0466 p.5] |
| 3 | GPIO3_IN | R | - | GPIO3 (PIN31) input level (same in both) | MULTI | [S0471 p.4], [S0466 p.5] |
| 2 | GPIO4_IN | R | - | GPIO4 (PIN32) input level (V1.1: "GPIO2") | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.4], [S0466 p.5] |
| 1 | GPIO5_IN | R | - | GPIO5 (PIN1) input level (V1.1: "GPIO1") | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.4], [S0466 p.5] |
| 0 | GPIO6_IN | R | - | GPIO6 (PIN2) input level (V1.1: "GPIO0") | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.4], [S0466 p.5] |
| 15:7 | (undocumented) | R | - | not described; the 2020 list describes the field as "<7:0> GPIOs input indicator" | DS | [S0454 p.1] |

## Values used in practice

| Action | Context | Conf. | Sources |
|---|---|---|---|
| disable the pin's output in REG_33 (bit 14-n), read REG_0A, test bit (6-n) | Beken-style STM32 demo | SINGLE | [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L258-L274] |
| same with bit n numbering of the old reference driver (set REG_33 disable bit 8+n, read REG_0A >> n) | Beken reference driver in the opensheng repository (pin comments belong to an older chip) | SINGLE | [S0086 src/bk_driver.c#L738-L754] |

No Quansheng UV-K5 firmware read in this slice reads REG_0A.

## Notes

- Resolution: the V3-list numbering (GPIOn = bit 6-n) is used by every firmware that drives the outputs (see [REG_33](REG_33.md)), and the vendor STM32 demo uses it for inputs; the V1.1/TRM labels look like the bit index with pins numbered in reverse. See [conflicts](../../conflicts.md#c010) (GPIO bit numbering).
