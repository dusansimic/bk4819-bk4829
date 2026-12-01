---
reg: 0x33
chip: bk4819
name: GPIO output disable and output value
access: RW
reset: 0xFF00
documented_by_vendor: true
---

# REG_33: GPIO output-disable bits and output levels

High byte: per-pin output-disable (1 = output disabled, pin is an input, 0 = output driven). Low byte: output level when enabled. Bit 7 / 15 are not documented. Pin GPIOn uses bit (14 - n) in the high byte and bit (6 - n) in the low byte: GPIO0 (pin 28) is bits 14 and 6, GPIO6 (pin 2) is bits 8 and 0. This follows the 2021 V3 list and all firmware; the V1.1 table and TRM print the pin numbers the other way round (bit 14 as GPIO6 ... bit 8 as GPIO0). Reset 0xFF00 per V1.1 default table (all outputs disabled, all levels low). [S0471 p.7] [S0466 p.10-12] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | (undocumented) | RW | 1 | output-disable-like bit, not described; stock init writes it as 1 or 0 | DS | [S0466 p.25], [S0001 driver/bk4819.c#L66] |
| 14 | GPIO0_OUT_DIS | RW | 1 | GPIO0 (PIN28) output disable (V1.1/TRM label: GPIO6) | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.10] |
| 13 | GPIO1_OUT_DIS | RW | 1 | GPIO1 (PIN29); V1.1: GPIO5 | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.10] |
| 12 | GPIO2_OUT_DIS | RW | 1 | GPIO2 (PIN30); V1.1: GPIO4 | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.10-11] |
| 11 | GPIO3_OUT_DIS | RW | 1 | GPIO3 (PIN31) | DS | [S0471 p.7], [S0466 p.11] |
| 10 | GPIO4_OUT_DIS | RW | 1 | GPIO4 (PIN32); V1.1: GPIO2 | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 9 | GPIO5_OUT_DIS | RW | 1 | GPIO5 (PIN1); V1.1: GPIO1 | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 8 | GPIO6_OUT_DIS | RW | 1 | GPIO6 (PIN2); V1.1: GPIO0 | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] (bit 8 added in V1.1, p.27) |
| 7 | (undocumented) | RW | 0 | not described; nicFW and RT-890 use it as a filter-select output | SINGLE | [S0225 driver/bk4819.c#L28-L30] |
| 6 | GPIO0_OUT | RW | 0 | GPIO0 output level (1 = high when enabled) | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 5 | GPIO1_OUT | RW | 0 | GPIO1 level | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 4 | GPIO2_OUT | RW | 0 | GPIO2 level | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 3 | GPIO3_OUT | RW | 0 | GPIO3 level | DS | [S0471 p.7], [S0466 p.11] |
| 2 | GPIO4_OUT | RW | 0 | GPIO4 level | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 1 | GPIO5_OUT | RW | 0 | GPIO5 level | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.11] |
| 0 | GPIO6_OUT | RW | 0 | GPIO6 level | CONFLICT ([C010](../../conflicts.md#c010)) | [S0471 p.7], [S0466 p.12] |

The V3 numbering is confirmed independently by: DualTachyon's pin enumeration (GPIO0 = value bit 6 via a shift of 0x40 by the pin number), the stock UV-K5 decompile (same 0x40 shift), agrif's typed register (state0 = bit 6, disabled0 = bit 14), the Retevis C62 stock report (GPIO0..4 used as RF-path pins) [S0211 stock-firmware-report.md#L177-L180], and a Beken-style STM32 demo (`0x4040 >> n`). [S0001 driver/bk4819.c#L200-L209] [S0086 src/bk4819_ll.c#L487-L498] [S0040 bk4819/src/registers.rs#L402-L465] [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L164-L197] MULTI

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9000 | UV-K5 init (and all derived firmware): bit 15 and bit 12 set = GPIO2 (pin 30, unused) output disabled; GPIO0, 1, 3, 4, 5, 6 outputs enabled, all low | MULTI | [S0001 driver/bk4819.c#L65-L66], [S0002 driver/bk4819.c#L114], [S0075 src/driver/bk4819.c#L1212-L1213], [S0116 cross/rquansheng/src/bk4819/driver.rs#L179-L182] |
| 0x8000 then REG_35 = 0x0001 | stock UV-K5 decompile init (different state byte; interrupt on GPIO2 would be enabled by REG_35) | SINGLE | [S0086 src/bk4819_ll.c#L113-L116] |
| 0x1F00 (or 0x5700 on PCB 2.1 in OEFW fork) | RT-890 init (OEFW, nicFW): bits 12:8 disabled; 14:13 (and 15) enabled as outputs | MULTI | [S0225 driver/bk4819.c#L217], [S0235 nicfw/loop/radio.c#L353-L373], [S0269 driver/bk4819.c#L196-L200] |
| 0xEFEF | TinyRT Arduino library, GPIO4 only as an output | SINGLE | [S0009 src/BK4819.cpp#L333-L335] |
| 0x0060 (xor 0x0060 when LNA polarity inverted) | C62 custom firmware | SINGLE | [S0157 drivers/bk4819/radio.c#L25, L69] |
| not written during init (stays at reset) | RT-470X stock | SINGLE | [S0070 docs/bk4819.md#L36-L38, L91] |
| read-modify-write of mask bits in the low byte (and clearing mask << 8 to enable) | stock RT-470X `BK4819_SetGpioOut` | SINGLE | [S0070 docs/bk4819.md#L36-L38] |
| value shift: `gGpioOutState \|= 0x40 >> pin`, rewrite whole REG_33 | DualTachyon: set/clear one level bit | MULTI | [S0001 driver/bk4819.c#L200-L209], [S0086 src/bk4819_ll.c#L487-L498] |

K5 pin roles in DualTachyon: GPIO0 = RX enable (pin 28), GPIO1 = PA enable (pin 29), GPIO3 = UHF LNA (pin 31), GPIO4 = VHF LNA (pin 32), GPIO5 = red LED (pin 1), GPIO6 = green LED (pin 2). VHF/UHF LNA select: pin 32 high for < 280 MHz, pin 31 high otherwise, both low to disable. [S0001 driver/bk4819-regs.h#L97-L104] [S0001 driver/bk4819.c#L377-L389]

## Notes

- Output type (high/low, interrupt, squelch, ...) is selected in [REG_34](REG_34.md)/[REG_35](REG_35.md); a pin follows the REG_33 level only when its type is 0.
- RT-890 stock-derived firmware uses value bits 5, 6, 7 as UHF-LNA, VHF-LNA and an unknown filter line, with the matching low level selecting the filter. [S0225 driver/bk4819.c#L27-L31, L352-L377]
- Initial states differ: 0x9000 (DualTachyon) vs 0x8000 + REG_35 = 1 (stock decompile) vs 0x1F00 (RT-890). See [conflicts](../../conflicts.md#c012) (REG_33 init).
