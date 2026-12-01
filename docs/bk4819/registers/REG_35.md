---
reg: 0x35
chip: bk4819
name: GPIO output function select (GPIO0..GPIO2)
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_35: GPIO output function select, part 2

Output-type nibbles for the remaining three pins. With the V3 (2021) numbering and the vendor STM32 demo: <11:8> GPIO0 (pin 28), <7:4> GPIO1 (pin 29), <3:0> GPIO2 (pin 30). The V1.1 table and TRM print <11:8> = GPIO6, <7:4> = GPIO5, <3:0> = GPIO4. Type codes are the same as [REG_34](REG_34.md). Reset 0x0000. [S0471 p.8] [S0466 p.12] [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L202-L221]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 11:8 | GPIO0_TYPE | RW | 0 | pin 28 output type; V1.1: "GPIO6" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.8], [S0466 p.12] |
| 7:4 | GPIO1_TYPE | RW | 0 | pin 29 output type; V1.1: "GPIO5" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.8], [S0466 p.12] |
| 3:0 | GPIO2_TYPE | RW | 0 | pin 30 output type; V1.1: "GPIO4" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.8], [S0466 p.12] |
| 15:12 | (unused / GPIO0 in the 2020 list) | RW | 0 | the 2020 list assigns GPIO0..GPIO3 to <15:12>..<3:0> of REG_35 | CONFLICT ([C010](../../conflicts.md#c010)) | [S0454 p.4-5] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0001 | stock UV-K5 decompile init: GPIO2 (V3 numbering) set to type 1 = interrupt. TinyRT also writes 0x0001 after reset | SINGLE | [S0086 src/bk4819_ll.c#L116], [S0009 src/BK4819.cpp#L368] |
| 0x0000 | nicFW, RT-1000, RT-890 open firmware and its forks | MULTI | [S0225 driver/bk4819.c#L218], [S0235 nicfw/bk4819/bk4819.h#L37], [S0065 firmware/src/bk4819.c#L96] |
| not written | DualTachyon lineage, RT-470X stock | MULTI | [S0001 driver/bk4819.c#L33-L68], [S0070 docs/bk4819.md#L91-L92] |

## Notes

- With REG_35 = 1 the stock decompile enables the interrupt function on the pin that DualTachyon leaves disabled in REG_33 (0x9000); the interrupt pin is not wired to anything in the UV-K5, so the UV-K5 firmware polls [REG_0C](REG_0C.md). INFER (reasoning: both statements above)
- See [conflicts](../../conflicts.md#c010) (GPIO bit numbering).

See also (source conflicts): [C012](../../conflicts.md#c012) REG_33 / REG_35 initial state.
