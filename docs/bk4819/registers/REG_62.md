---
reg: 0x62
chip: bk4819
name: RF signal strength indicators (AGC RSSI / LNA peak, undocumented on BK4819)
access: R
reset: unknown
documented_by_vendor: false
---

# REG_62: RF signal-strength indicators

No BK4819 field table; the BK4829 table documents <14:8> as "signal strength after RxADC, LSB = dB" [S0486 p.33] DS. BK4819 firmware reads two bytes: an AGC RSSI and an LNA-peak RSSI. The byte assignment is inconsistent among sources.

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 14:8 | RXADC_SIGNAL | R | - | Signal strength after RxADC, LSB = 1 dB (BK4829 table) | DS | [S0486 p.33] |
| 15:8 vs 7:0 | AGC_RSSI / LNA_PEAK | R | - | S0002 reads <15:8> as "AGC RSSI" and <7:0> as "LNA peak RSSI"; S0075 reads <15:8> as AGC RSSI and <7:0> as LNA peak; S0170 reads <15:8> as LNA peak and <7:0> as AGC RSSI | CONFLICT ([C032](../../conflicts.md#c032)) | [S0002 driver/bk4819.c#L383-L390], [S0075 src/driver/bk4819.c#L1063-L1066], [S0170 src/drivers/src/bk4829.rs#L593-L600] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| (173<<8)\|143 | OneOfEleven writes the register ("TBR"; S9+30 and S9 suggested thresholds) although it is presented as an indicator | SINGLE | [S0002 driver/bk4819.c#L390] |
| read, 8-bit | Spectrum "agc_rssi" field: `0x62`, offset 8 | SINGLE | [S0042 app/spectrum.c#L934] |

## Notes

- Mixed read/write behaviour: S0002's write contradicts the indicator interpretation; whether the write is ignored is not recorded. See conflicts.
