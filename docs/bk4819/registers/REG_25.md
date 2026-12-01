---
reg: 0x25
chip: bk4819
name: Undocumented (default 0xC1BA)
access: RW
reset: 0xC1BA
documented_by_vendor: false
---

# REG_25: Undocumented word

Listed only in the default-value table (0xC1BA). The Retevis C62 stock init writes the same value; the old Beken STM32 demo has it in its (disabled) "Others Setting" block. [S0466 p.25] [S0211 reconstructed/radio/bk4819.c#L176]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | (undocumented) | RW | 0xC1BA | no description | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xC1BA | C62 stock init (equals reset value); Beken demo "Others Setting" block (disabled by `#if 0`) | MULTI | [S0211 reconstructed/radio/bk4819.c#L176], [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L304] |

## Notes

- BK4829 firmware also writes 0xC1BA (RT-950 Pro, nicAI950). [S0096 src/drivers/bk4829.c#L206] [S0147 Source/radio.c#L21] (K5a)
