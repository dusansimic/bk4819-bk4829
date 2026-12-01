---
reg: 0x2B
chip: bk4819
name: AF filter and DC-cancel control
access: RW
reset: 0xC000
documented_by_vendor: true
---

# REG_2B: AF filter enables / DC cancellation

Bit 15 and 14 enable DC cancellation after FM demodulation (for sub-audio and for audio). Bits 10..8 disable parts of the AF receive chain, bits 2..0 disable parts of the AF transmit chain; a set bit disables the filter. Reset 0xC000 (DC cancels on, all filters on). [S0466 p.8-9] [S0463 p.8-9]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | CxCSS_DC_CANCEL_EN | RW | 1 | enable CTCSS/CDCSS DC cancellation after FM demodulation | DS | [S0466 p.8] |
| 14 | AF_DC_CANCEL_EN | RW | 1 | enable AF DC cancellation after FM demodulation | DS | [S0466 p.8] |
| 10 | RX_HPF300_DIS | RW | 0 | 1 = disable AF RX HPF (300 Hz) | DS | [S0466 p.8], [S0463 p.8] |
| 9 | RX_LPF3K_DIS | RW | 0 | 1 = disable AF RX LPF (3 kHz) | DS | [S0466 p.9], [S0463 p.8] |
| 8 | RX_DEEMPH_DIS | RW | 0 | 1 = disable AF RX de-emphasis | DS | [S0466 p.9], [S0463 p.8] |
| 2 | TX_HPF300_DIS | RW | 0 | 1 = disable AF TX HPF (300 Hz) | DS | [S0466 p.9], [S0463 p.9] |
| 1 | TX_LPF1_DIS | RW | 0 | 1 = disable AF TX LPF1 | DS | [S0466 p.9], [S0463 p.9] |
| 0 | TX_PREEMPH_DIS | RW | 0 | 1 = disable AF TX pre-emphasis | DS | [S0466 p.9], [S0463 p.9] |

Bits 15 and 14 exist only in the 2021 V3 list and V1.1; the 2020 list does not mention them. [S0454 p.3] [S0471 p.6]

## Values used in practice

| Value / expression | Context | Conf. | Sources |
|---|---|---|---|
| set bit 9 / bit 10 / both | OneOfEleven experimental block (commented): disable RX LPF, HPF, or both | SINGLE | [S0002 driver/bk4819.c#L142-L145] |
| (REG_2B & 0xF8F8) \| 0x0707 | "flat" audio (all six filters off) for digital modes; restore by masking | SINGLE | [S0540 driver/bk4819.c#L707-L712], [S0157 drivers/bk4819/radio.c#L43] |
| (REG_2B & ~0x0700) \| (narrow ? 0 : 0x0100) \| 0x07 | RT-1000 AM transmit: TX filters off, de-emphasis off for wide | SINGLE | [S0065 firmware/src/radio.c#L233-L235] |
| bits 10:8 from the "AF filter" setting; all six set when setting = 8 | nicFW user setting `afFilters` | SINGLE | [S0235 nicfw/bk4819/bk4819.c#L227-L233] |
| 0x0600 (AM) / 0x0000 (FM) | AM mode of hawk5 / reborn (RX HPF and LPF off); BK4829 K1 heritage | SINGLE | [S0075 src/driver/bk4819.c#L506], [S0129 src/drivers/bk48x9/bk4819.c#L236] |

## Notes

- The all-filters-bypass for DMR/digital also needs REG_47 and REG_7E (K2b); see the TRM digital section. [S0463 p.41] DS
- Written only in special modes by Quansheng firmware; default init leaves it at reset.
