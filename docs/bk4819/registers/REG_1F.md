---
reg: 0x1F
chip: bk4819
name: RF PLL / VCO trim bits
access: RW
reset: 0xA656
documented_by_vendor: true
---

# REG_1F: RF VCO / PLL charge-pump and divider trim bits

Analog trim fields of the RF PLL and VCO. The vendor gives bit names only; the default-value table and the field-default list in the same document disagree (0xA656 vs 0x8858), and firmwares write one of two different words. [S0466 p.7-8] [S0466 p.26]

## Fields

| Bits | Name | Access | Reset (field list) | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | VCO_REGVCO_VBIT | RW | 0b1000 | RF VCO regvco vbit | DS | [S0466 p.7] |
| 11:8 | PLL_CP_BIT_0 | RW | 0b1000 | RF PLL charge-pump bit 0 | DS | [S0466 p.7] |
| 7:6 | PLL_R_BIT_0 | RW | 0b01 | RF PLL R bit 0 | DS | [S0466 p.7] |
| 5:4 | PLL_R_BIT_1 | RW | 0b01 | RF PLL R bit 1 | DS | [S0466 p.8] |
| 3:0 | PLL_CP_BIT_1 | RW | 0b1000 | RF PLL CP bit 1 | DS | [S0466 p.8] |

Concatenating the field defaults gives 0x8858; the default-value table of V1.1 says 0xA656 (V1.1 corrected the 1E/1F defaults), the 2021 V3 list says 0x5454. The Beken reference code writes 0x5454 with the comment "set rfpll_regvco_vbit=0001 to save current" (0x5454 has 0101 in bits 15:12, not 0001). [S0466 p.26] [S0471 p.16] [S0086 src/bk_driver.c#L63]

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x5454 | init of every DualTachyon-lineage firmware, Beken reference driver, Kezii's Rust port, airband ESP32 firmware | MULTI | [S0001 driver/bk4819.c#L63], [S0086 src/bk_driver.c#L63], [S0116 cross/rquansheng/src/bk4819/driver.rs#L168-L173], [S0144 firmware/main/airband_bk4819.c#L68] |
| 0xA656 | init tables of stock-derived firmware/RE for RT-890, RT-470X, Talkpod, A36Plus, TD-H3, RT-1000 and C62 | MULTI | [S0225 driver/bk4819.c#L220], [S0070 docs/bk4819.md#L70], [S0195 docs/stock-firmware.md#L67], [S0108 Drivers/BK4819/bk4819.c#L142], [S0125 fw/bk4819.c#L71], [S0065 firmware/src/bk4819.c#L98], [S0211 reconstructed/radio/bk4819.c#L175] |
| 0x1454 | STM32 demo board | SINGLE | [S0224 Demos/F103C8T6_hal-lib_demo/#_Application/BK4819_SPI_#_HAL_GPIO_EXTI_USART_DMA_SPI/Core/Src/bk4819.c#L302] |

## Notes

- Both words are used in working radios. The K5 stock decompile writes REG_1F from an unresolved literal after the DTMF table (0x5454 in the DualTachyon port). [S0086 src/bk4819_ll.c#L111]
- BK4829 firmwares use 0xC65A (K1) or 0x865A (RT-950 Pro) here (K5a). [S0005 App/driver/bk4829.c#L181] [S0096 src/drivers/bk4829.c#L203]
- See [conflicts](../../conflicts.md#c052) (REG_1E/REG_1F defaults and meaning).
