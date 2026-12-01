---
reg: 0x30
chip: bk4829
name: Block enables / operating mode
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_30: Block enables / operating mode

Master enable word for the analog and digital blocks [S0486 p.14-15]: bit 15 VCO calibration (a 0-to-1 transition recalibrates the VCO), bits 13:10 RX link (LNA, mixer, PGA, ADC; 1111 = on), bit 9 AF DAC, bits 7:4 PLL/VCO (1111 = on), bit 3 PA gain, bit 2 MIC ADC, bit 1 TX DSP, bit 0 RX DSP. Every operating mode of every examined firmware is a different value of this register; changing mode means writing 0 (or a partial value) and then the target value.

BK4819 equivalent: same ([REG_30](../../bk4819/registers/REG_30.md)). Identical field list and reset value 0x0000 [S0466 p.9-10].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | VCO_CALIB_EN | RW | 0 | VCO calibration enable (1 = enable) | DS | [S0486 p.14-15] |
| 13:10 | RX_LINK_EN | RW | 0 | RX link enable (LNA, mixer, PGA, ADC); 1111 = enable, 0000 = disable | DS | [S0486 p.14-15] |
| 9 | AF_DAC_EN | RW | 0 | AF DAC enable | DS | [S0486 p.14-15] |
| 7:4 | PLL_VCO_EN | RW | 0 | PLL/VCO enable; 1111 = enable, 0000 = disable | DS | [S0486 p.14-15] |
| 3 | PA_GAIN_EN | RW | 0 | PA gain enable | DS | [S0486 p.14-15] |
| 2 | MIC_ADC_EN | RW | 0 | MIC ADC enable | DS | [S0486 p.14-15] |
| 1 | TX_DSP_EN | RW | 0 | TX DSP enable | DS | [S0486 p.14-15] |
| 0 | RX_DSP_EN | RW | 0 | RX DSP enable | DS | [S0486 p.14-15] |
| 14, 8 | (undocumented) | RW | - | Set in every receive and transmit value (0xBFF1 sets bit 8, 0xC1FE sets bits 14 and 8) but not described by the vendor | INFER | [S0046 openocd/fw_annotated.c#L18447], [S0046 openocd/fw_annotated.c#L18518] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0200 then, after about 50 us, 0xBFF1 | Receive on (K1 and RT-950 Pro stock): AF DAC only first, then the whole receive chain; the bit 15 0-to-1 edge recalibrates the VCO | MULTI | [S0084 drivers/bk4829/src/lib.rs#L363-L369], [S0096 src/drivers/bk4829.c#L462-L470], [S0083 manual/33-power-battery.md#L53] |
| 0x0000 then 0xBFF1 | Receive on as the K1 firmware does it (no intermediate 0x0200) | MULTI | [S0005 App/driver/bk4829.c#L874], [S0005 App/driver/bk4829.c#L877], [S0046 openocd/fw_annotated.c#L18447], [S0095 v7/board/bk4829.c#L269-L270], [S0237 docs/bk4829-uvk1-v3-profile.md#L15-L16] |
| 0x0200 (wide) or 0x0000 (narrow), about 50 us, then 0xC1FE (mic) or 0xC3FA (tones) | Key the transmitter, RT-950 Pro stock; bit 15 0-to-1 recalibrates the VCO | SINGLE | [S0084 drivers/bk4829/src/tx.rs#L66-L69] |
| 0xC3FE / 0xFFF7 | "TX" and "internal TX-to-RX loopback" values named in a Rust kernel driver | SINGLE | [S0170 src/drivers/src/bk4829/registers.rs#L89-L91] |
| 0x0000 | `BK4819_RX_TurnOn`, `BK4819_PrepareToPlayTone`, `BK4819_Sleep` (+25 more) | MULTI | [S0005 App/driver/bk4829.c#L874], [S0046 openocd/fw_annotated.c#L18446], [S0096 src/drivers/bk4829.c#L364], [S0084 drivers/bk4829/src/lib.rs#L373], [S0170 src/drivers/src/bk4829.rs#L616], [S0095 v7/board/bk4829.c#L195] |
| 0x0302 | `BK4819_Enable_AfDac_DiscMode_TxDsp`, `begin_tone_sequence`, `bk4829_key_beep_poll` | MULTI | [S0005 App/driver/bk4829.c#L1846], [S0046 openocd/fw_annotated.c#L18466], [S0170 src/drivers/src/bk4829.rs#L369], [S0095 v7/board/bk4829.c#L477] |
| 0xBFF1 | `BK4819_RX_TurnOn`, `BK48X9_RX_TurnOn`, `bk4829_set_frequency` (+6 more) | MULTI | [S0005 App/driver/bk4829.c#L877], [S0046 openocd/fw_annotated.c#L18447], [S0096 src/drivers/bk4829.c#L308], [S0095 v7/board/bk4829.c#L270] |
| 0xC1FE | `BK4819_PlaySingleTone`, `BK4819_TxOn_Beep`, `BK4819_ExitDTMF_TX` (+4 more) | MULTI | [S0005 App/driver/bk4829.c#L1061], [S0046 openocd/fw_annotated.c#L18518], [S0096 src/drivers/bk4829.c#L359] |
| 0x0200 | `bk4829_set_frequency`, `bk4829_set_mode` | SINGLE | [S0096 src/drivers/bk4829.c#L306] |
| 0xC3FA | stock firmware write | SINGLE | [S0046 openocd/fw_annotated.c#L19818] |

## Notes

- Do not write REG_30 = 0 on a receiving chip whose audio is open: bit 9 is the AF DAC and clearing it clicks in a shared speaker amplifier [S0437]. SINGLE
- Sleep = REG_30 0 followed by REG_37 0x1D00; wake = REG_37 0x9D1F then the receive sequence [S0083 manual/33-power-battery.md#L43]. SINGLE
- A frequency counter/scan step re-writes 0x0200 then 0xBFF1 after every frequency change so that the VCO is recalibrated [S0083 manual/21-scope.md#L41]. SINGLE
- Decoded with the vendor fields: 0xBFF1 = VCO cal + RX link + AF DAC + PLL/VCO + RX DSP; 0xC1FE = VCO cal + PLL/VCO + PA gain + MIC ADC + TX DSP; 0xC3FA = as 0xC1FE with AF DAC instead of MIC ADC (tone/FSK transmit); 0x0302 = AF DAC + TX DSP (+ bit 8), used to play beeps and DTMF; 0x0200 = AF DAC only. This is our decode. INFER

- The Hertzz58 RT-950 Pro firmware documents REG_30 with a different bit assignment in a comment ("from community RE"): bit 15 PA enable, 14 MIC ADC, 13 TX DSP, 10 RX enable, 9 VCO calibrate, 5 PLL, 3 band select, 2 IF chip, 1 XTAL, 0 band gap. This contradicts the vendor field table (bit 15 VCO calibration, 13:10 RX link, 9 AF DAC, 7:4 PLL/VCO, 3 PA gain, 2 MIC ADC, 1 TX DSP, 0 RX DSP) and the observed words above (e.g. 0xBFF1 sets bit 15 for RX); the vendor layout is used on this page and the comment is not relied on. [S0096 src/drivers/bk4829.c#L325-L345] [S0466 p.9-10] INFER
