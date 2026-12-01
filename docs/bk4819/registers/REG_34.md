---
reg: 0x34
chip: bk4819
name: GPIO output function select (GPIO3..GPIO6)
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_34: GPIO output function select, part 1

Each pin has a 4-bit "output type": 0 = follows the level bit in [REG_33](REG_33.md), other values route an internal signal to the pin. REG_34 holds four pins, [REG_35](REG_35.md) the other three. With the V3 (2021) numbering, which matches the vendor's own STM32 demo: <15:12> GPIO3 (pin 31), <11:8> GPIO4 (pin 32), <7:4> GPIO5 (pin 1), <3:0> GPIO6 (pin 2). The V1.1 table and the TRM print <15:12> = GPIO3, <11:8> = GPIO2, <7:4> = GPIO1, <3:0> = GPIO0 instead. Reset 0x0000. [S0471 p.7-8] [S0466 p.12] [S0463 p.35] [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L223-L249]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | GPIO3_TYPE | RW | 0 | pin 31 output type (same in both numberings) | MULTI | [S0471 p.7], [S0466 p.12] |
| 11:8 | GPIO4_TYPE | RW | 0 | V3: GPIO4 (pin 32); V1.1: "GPIO2" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.12] |
| 7:4 | GPIO5_TYPE | RW | 0 | V3: GPIO5 (pin 1); V1.1: "GPIO1" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.12] |
| 3:0 | GPIO6_TYPE | RW | 0 | V3: GPIO6 (pin 2); V1.1: "GPIO0" | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.12] |

Type codes (4 bits): 0 high/low from REG_33, 1 interrupt, 2 squelch result, 3 VOX, 4 CTCSS/CDCSS comparison result, 5 CTCSS result, 6 CDCSS result, 7 tail detection result, 8 DTMF/5-tone symbol received flag, 9 CTCSS/CDCSS digital wave, others reserved. [S0466 p.12] [S0471 p.7-8] DS

The 2020 V3 list places GPIO4 at <15:12>, GPIO5 at <11:8>, GPIO6 at <3:0> (a third arrangement, no <7:4> entry). [S0454 p.4]

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | nicFW init, RT-1000 init, hawk5-era drivers: all pins plain high/low | MULTI | [S0235 nicfw/bk4819/bk4819.h#L36], [S0065 firmware/src/bk4819.c#L95], [S0079 src/bk4819.c#L214] |
| not written by DualTachyon, the stock RT-470X firmware or Talkpod | stays at reset | MULTI | [S0070 docs/bk4819.md#L91-L92], [S0001 driver/bk4819.c#L33-L68] |
| read-modify-write (type << (4 x position)) | Beken STM32 demo `SetGpioOut`; the older Beken reference code uses type << (num & 3) (shifts 0..3, a bug-like difference) | SINGLE | [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L223-L249], [S0086 src/bk_driver.c#L721-L728] |

## Notes

- Interrupt output: the TRM says any GPIO may output the interrupt with type 1; the chip's interrupt line is active high. [S0463 p.30]
- The TinyRT library writes 0x0000 here and 0x0001 to REG_35 right after reset. [S0009 src/BK4819.cpp#L368-L376]
- See [conflicts](../../conflicts.md#c010) (GPIO bit numbering).
