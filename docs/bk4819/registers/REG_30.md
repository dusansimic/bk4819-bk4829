---
reg: 0x30
chip: bk4819
name: Block enables (RX/TX mode control)
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_30: Signal-path block enables (RX / TX / tone modes)

The master enable word. Each field powers one block of the transceiver (VCO calibration, RX analog link, AF DAC, PLL/VCO, PA gain, mic ADC, TX DSP, RX DSP). Receive, transmit, local tone and idle are all just different REG_30 values; the mode is changed by writing 0x0000 and then the new word. Reset value 0x0000 (everything off). [S0466 p.9-10] [S0463 p.25] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | VCO_CALIB_EN | RW | 0 | VCO calibration enable; a 0 -> 1 transition makes the chip re-calibrate, used to re-lock after a retune | DS | [S0466 p.9], [S0463 p.25] |
| 14 | (undocumented) | RW | 0 | set to 1 in the TX words 0xC1FE / 0xC3FA, 0 in RX; DualTachyon's header names it "ENABLE_UNKNOWN" | SINGLE | [S0001 driver/bk4819-regs.h#L192], [S0001 driver/bk4819.c#L586-L597] |
| 13:10 | RX_LINK_EN | RW | 0 | RX link (LNA/mixer/PGA/ADC): 1111 enable, 0000 disable | DS | [S0466 p.9], [S0463 p.25] |
| 9 | AF_DAC_EN | RW | 0 | AF DAC enable | DS | [S0466 p.9], [S0463 p.25] |
| 8 | DISC_MODE_DIS | RW | 0 | "DISC mode disable": 1 = disabled (normal radio operation), 0 = enabled (baseband / discriminator-input mode). Present in the 2020 list and the 2021 application note; missing from the V1.1 table and TRM | DS | [S0454 p.4], [S0027 p.20] |
| 7:4 | PLL_VCO_EN | RW | 0 | PLL/VCO: 1111 enable, 0000 disable | DS | [S0466 p.9], [S0463 p.25] |
| 3 | PA_GAIN_EN | RW | 0 | PA gain enable | DS | [S0466 p.9-10], [S0463 p.25] |
| 2 | MIC_ADC_EN | RW | 0 | MIC ADC enable | DS | [S0466 p.10], [S0463 p.25] |
| 1 | TX_DSP_EN | RW | 0 | TX DSP enable | DS | [S0466 p.10], [S0463 p.25] |
| 0 | RX_DSP_EN | RW | 0 | RX DSP enable | DS | [S0466 p.10], [S0463 p.25] |

DualTachyon's header names bit 8 "ENABLE_DISC_MODE" and sets it to 1 in all normal modes, i.e. its name has the opposite sense of the vendor's "DISC Mode Disable". The value 1 in normal modes agrees with the vendor (disable = 1). [S0001 driver/bk4819-regs.h#L195-L222] [S0454 p.4]

## Values used in practice

| Value | Meaning (bits) | Context | Conf. | Sources |
|---|---|---|---|---|
| 0x0000 | all off | idle / switch point; always written before changing mode (also current ~3 mA "RF idle") | MULTI | [S0001 driver/bk4819.c#L364], [S0001 driver/bk4819.c#L514-L517], [S0086 src/bk_driver.c#L420-L423], [S0070 docs/bk4819.md#L101], [S0235 nicfw/bk4819/bk4819.c#L142] |
| 0xBFF1 | 15,13:10,9,8,7:4,0 | receive (VCO cal, RX link, AF DAC, DISC off, PLL/VCO, RX DSP) | MULTI | [S0001 driver/bk4819.c#L374], [S0086 src/bk_driver.c#L397], [S0225 driver/bk4819.c#L286], [S0070 docs/bk4819.md#L102], [S0195 docs/stock-firmware.md#L71-L72], [S0235 nicfw/bk4819/bk4819.c#L122] |
| 0xC1FE | 15,14,8,7:4,3,2,1 | transmit with microphone (PA gain, MIC ADC, TX DSP; AF DAC off) | MULTI | [S0001 driver/bk4819.c#L537], [S0086 src/bk_driver.c#L389], [S0225 driver/bk4819.c#L525], [S0070 docs/bk4819.md#L103], [S0235 nicfw/bk4819/bk4819.c#L291] |
| 0xC3FA | 15,14,9,8,7:4,3,1 | transmit a generated tone (no mic ADC, AF DAC on for side tone) | MULTI | [S0001 driver/bk4819.c#L584-L598], [S0086 src/bk_driver.c#L380], [S0070 docs/bk4819.md#L105], [S0225 driver/bk4819.c#L520, L599], [S0235 nicfw/bk4819/bk4819.c#L276] |
| 0x0302 | 9,8,1 | local tone/beep with no RF (AF DAC + TX DSP) | MULTI | [S0001 driver/bk4819.c#L938-L939], [S0086 src/bk_driver.c#L317], [S0070 docs/bk4819.md#L104], [S0225 driver/bk4819.c#L517] |
| 0x0200 | 9 | intermediate write between 0x0000 and RX/TX word (AF DAC only) | MULTI | [S0225 driver/bk4819.c#L285, L595], [S0195 docs/stock-firmware.md#L75, L79], [S0070 docs/bk4819.md#L97-L98], [S0065 firmware/src/bk4819.c#L120, L178] |
| 0xBDF1 | 0xBFF1 with bit 9 cleared | nicFW: receive with AF DAC off (squelch closed) | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L125-L128, L142-L148] |
| 0xC2FE / 0xC0FE\|bit 9 | 15,14,9,7:4,3,2,1 (bit 8 = 0 -> DISC mode on) | baseband RX with VCO output on PIN RFO (Beken RF_Rxon_Disc); RT-1000 AM transmit | SINGLE | [S0086 src/bk_driver.c#L408-L418], [S0065 firmware/src/radio.c#L240], [S0027 p.20] |
| 0x0206 | 9,2,1 | baseband RX without VCO output (Beken variant) | SINGLE | [S0086 src/bk_driver.c#L416] |
| 0x0004 for ~250 ms | 2 | MIC ADC alone to settle the mic-line DC bias before digital modes (RX DSP must be off) | SINGLE | [S0131 driver/bk4819.c#L99-L104], [S0157 drivers/bk4819/radio.c#L188-L199] |
| REG_30 with bit 15 cleared, then original value again | re-trigger VCO calibration after writing a new frequency (RX re-tune without leaving RX) | MULTI | [S0002 driver/bk4819.c#L579-L592], [S0268 driver/bk4819.c#L930-L941], [S0129 src/drivers/bk48x9/common.c#L156-L160] |
| read-modify-write of bit 2 | enable/disable the MIC ADC alone | MULTI | [S0195 drivers/bk4819.c#L520, L537], [S0070 docs/bk4819.md#L107] |

The first write 0x0200 depends on the channel in the RT-470X stock firmware: 0x0200 when wide (not narrow) and mode is RX or TX, otherwise 0x0000. [S0070 docs/bk4819.md#L97-L98] SINGLE

## Notes

- Order for an ordinary RX start in the DualTachyon lineage: REG_37 = 0x1F0F, REG_30 = 0, REG_30 = 0xBFF1. TX: REG_37 = 0x1D0F, REG_52 = 0x028F, REG_30 = 0, REG_30 = 0xC1FE. See [init sequences](../sequences/init.md) and [REG_37](REG_37.md). [S0001 driver/bk4819.c#L361-L374, L532-L538]
- 0xC1FE in TX has AF DAC off (bit 9 = 0); to monitor the transmit audio locally, tone-transmit mode 0xC3FA sets it.
- The application note describes RF_Rxon_Disc() as receiving baseband demodulated by an external IF chip into MICP/MICN, filtered and decoded inside the BK4819, and output on EARO; the VCO can optionally be sent out on PAOUT for an external mixer. [S0027 p.20]
- The Beken reference TX word 0xC1FE is the same constant used by all K5 forks; there are no vendor-documented separate TX-with-tone states. [S0463 p.25]

See also (source conflicts): [C021](../../conflicts.md#c021) REG_30 bit 8 meaning.
