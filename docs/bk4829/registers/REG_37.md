---
reg: 0x37
chip: bk4829
name: Regulator, crystal and band-gap control
access: RW
reset: 0x1F00
documented_by_vendor: true
---

# REG_37: Regulator, crystal and band-gap control

Supply and reference control [S0486 p.20-21]: bit 15 DSP enable, bits 14:12 DSP voltage, bits 11/10/9 ANA/VCO/RF LDO output select (1 = 2.7 V, 0 = 2.4 V), bit 8 dac_drv2_en, bits 7/6/5 ANA/VCO/RF LDO bypass, bits 4/3/2 ANA/RF/VCO LDO enable, bit 1 crystal enable, bit 0 band-gap enable. Reset 0x1F00 [S0486 p.39]. All examined firmware writes 0x9D1F at start-up and in transmit, and 0x9F1F (RF LDO at 2.7 V) in receive.

BK4819 equivalent: differs (see below) ([REG_37](../../bk4819/registers/REG_37.md)). Bit layout differs: the BK4819 document has a PLL LDO selector/bypass (bits 8 and 4), a reserved bit 3 and the DSP enable at bit 2 [S0466 p.13-14]; the BK4829 table has dac_drv2_en at bit 8, ANA/RF/VCO LDO enables at bits 4:2 and the DSP enable at bit 15.

Reset value (whole word): 0x1F00 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | DSP_EN | RW | 0 | DSP Enable. | DS | [S0486 p.20] |
| 14:12 | DSP_VOLTAGE_SETTING | RW | 0b001 | DSP Voltage Setting. | DS | [S0486 p.20] |
| 11 | ANA_LDO_SEL | RW | 1 | ANA LDO Selection. 1=2.7v, 0=2.4v | DS | [S0486 p.20] |
| 10 | VCO_LDO_SEL | RW | 1 | VCO LDO Selection. 1=2.7v, 0=2.4v | DS | [S0486 p.20] |
| 9 | RF_LDO_SEL | RW | 1 | RF LDO Selection. 1=2.7v, 0=2.4v | DS | [S0486 p.20] |
| 8 | DAC_DRV2_EN | RW | 1 | dac_drv2_en | DS | [S0486 p.20] |
| 7 | ANA_LDO_BYPASS | RW | 0 | ANA LDO Bypass. 1=Bypass, 0=Enable. | DS | [S0486 p.20] |
| 6 | VCO_LDO_BYPASS | RW | 0 | VCO LDO Bypass. 1=Bypass, 0=Enable. | DS | [S0486 p.20] |
| 5 | RF_LDO_BYPASS | RW | 0 | RF LDO Bypass. 1=Bypass, 0=Enable. | DS | [S0486 p.20] |
| 4 | ANA_LDO_EN | RW | 0 | ANA LDO ENABLE | DS | [S0486 p.20] |
| 3 | RF_LDO_EN | RW | 0 | RF LDO ENABLE | DS | [S0486 p.21] |
| 2 | VCO_LDO_EN | RW | 0 | 1=Enable, 0=Disable. VCO LDO ENABLE | DS | [S0486 p.21] |
| 1 | XTAL_EN | RW | 0 | XTAL Enable. 1=Enable, 0=Disable. | DS | [S0486 p.21] |
| 0 | BAND_GAP_EN | RW | 0 | Band-Gap Enable. 1=Enable, 0=Disable. | DS | [S0486 p.21] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x9D1F | Start-up and transmit: everything enabled, RF LDO 2.4 V | MULTI | [S0005 App/driver/bk4829.c#L109], [S0046 openocd/fw_annotated.c#L19391], [S0084 drivers/bk4829/src/lib.rs#L123], [S0170 src/drivers/src/bk4829.rs#L1522] |
| 0x9F1F | Receive: as 0x9D1F with bit 9 set (RF LDO 2.7 V); written before REG_30 when receive is turned on | MULTI | [S0005 App/driver/bk4829.c#L871], [S0046 openocd/fw_annotated.c#L19522], [S0095 v7/board/bk4829.c#L267], [S0084 drivers/bk4829/src/lib.rs#L151] |
| 0x1D00 | Sleep: after REG_30 = 0; DSP enable (bit 15) and the enables in bits 4:0 are cleared, supply selections kept | MULTI | [S0005 App/driver/bk4829.c#L1078], [S0046 openocd/fw_annotated.c#L19678], [S0084 drivers/bk4829/src/lib.rs#L152] |

## Notes

- Wake-up: write 0x9D1F, then REG_30 receive sequence; a chip that is awake and receiving reads 0x9F1F [S0083 manual/33-power-battery.md#L43]. SINGLE
- When only REG_30 is turned off while broadcast audio plays, REG_37 is left on so the supply does not click [S0083 manual/33-power-battery.md#L54]. SINGLE
- The 0x9F1F receive setting was part of the factory squelch/RSSI calibration conditions [S0084 drivers/bk4829/src/lib.rs#L149-L151]. SINGLE

