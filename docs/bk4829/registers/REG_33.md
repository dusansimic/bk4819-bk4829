---
reg: 0x33
chip: bk4829
name: GPIO output control
access: RW
reset: 0xFF00
documented_by_vendor: true
---

# REG_33: GPIO output control

Per-pin output disable (bits 14:8 = GPIO6..GPIO0, 1 = output disabled) and output value (bits 6:0 = GPIO6..GPIO0, 1 = high when the output is enabled) [S0486 p.16-17]. Reset 0xFF00 [S0486 p.39] (all outputs disabled, bit 15 set). Pin map: GPIO0 = PIN2, GPIO1 = PIN1, GPIO2 = PIN32, GPIO3 = PIN31, GPIO4 = PIN30, GPIO5 = PIN29, GPIO6 = PIN28 [S0486 p.16-17]. On radios these pins drive board functions (RX-path selector, PA enable, LEDs).

BK4819 equivalent: same ([REG_33](../../bk4819/registers/REG_33.md)). Identical definition and reset value [S0466 p.10-12]; the BK4819 document gives no pin numbers.

Reset value (whole word): 0xFF00 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14 | GPIO6_OUT_DIS | RW | 1 | GPIO6 (PIN28) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 13 | GPIO5_OUT_DIS | RW | 1 | GPIO5 (PIN29) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 12 | GPIO4_OUT_DIS | RW | 1 | GPIO4 (PIN30) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 11 | GPIO3_OUT_DIS | RW | 1 | GPIO3 (PIN31) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 10 | GPIO2_OUT_DIS | RW | 1 | GPIO2 (PIN32) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 9 | GPIO1_OUT_DIS | RW | 1 | GPIO1 (PIN1) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 8 | GPIO0_OUT_DIS | RW | 1 | GPIO0 (PIN2) Output Disable. 1=Output Disable; 0=Output Enable. | DS | [S0486 p.16] |
| 6 | GPIO6_OUT_VALUE | RW | 0 | GPIO6 (PIN28) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.16] |
| 5 | GPIO5_OUT_VALUE | RW | 0 | GPIO5 (PIN29) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.17] |
| 4 | GPIO4_OUT_VALUE | RW | 0 | GPIO4 (PIN30) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.17] |
| 3 | GPIO3_OUT_VALUE | RW | 0 | GPIO3 (PIN31) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.17] |
| 2 | GPIO2_OUT_VALUE | RW | 0 | GPIO2(PIN32) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.17] |
| 1 | GPIO1_OUT_VALUE | RW | 0 | GPIO1 (PIN1) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.17] |
| 0 | GPIO0_OUT_VALUE | RW | 0 | GPIO0 (PIN2) Output Value. 1= High when Output Enable; 0=Low when Output Enable. | DS | [S0486 p.17] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9000 | Initial value in K1 firmware: all pin outputs low, only the GPIO4 output disabled; bit 15 set (undocumented); also in K1 stock | MULTI | [S0005 App/driver/bk4829.c#L200], [S0046 openocd/fw_annotated.c#L19438] |
| 0x9004 / 0x9008 / 0x9044 / 0x9048 | UV-K1 board: bit 2 selects the VHF path (below 280 MHz), bit 3 the UHF path, bit 6 is the receive enable, as derived from stock behaviour | SINGLE | [S0237 docs/bk4829-uvk1-v3-profile.md#L21-L24] |

## Notes

- Bits are shadowed in firmware (a RAM copy is re-written on every change) because the register is write-mostly and several functions share it [S0005 App/driver/bk4829.c#L441]. SINGLE
- Board specific: on the K5V3/K1 radio the PA enable is the BK4829 pin 29 output (bit 5, mask 0x20) [S0533 sim/renode/PY32_BK4819.cs#L398-L400]. SINGLE

**GPIO labels:** this page uses the V1.1/BK4829-datasheet pin labels (GPIO0 = PIN2 ... GPIO6 = PIN28). Conflict [C010](../../conflicts.md#c010) (GPIO numbering) applies to BK4829 as well as BK4819: the 2021 V3 list and stock firmware use the legacy labels (PIN28 = GPIO0 ... PIN2 = GPIO6), so legacy label n = 6 - n shown here; pin number and register bit position are identical under both labelings. [S0486 p.16-19] [S0471 p.7] DS

See also (source conflicts): [C010](../../conflicts.md#c010) GPIO numbering (pin to GPIOn label and register bits).
