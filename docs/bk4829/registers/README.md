# BK4829 register map

Index of every BK4829 register page. Sources: Beken BK4829 Registers Table V1.0 [S0486] (vendor definitions and reset values), cross-checked against the BK4819 Registers V1.1 [S0466] and the BK4829 firmware implementations listed in [../../sources.md](../../sources.md).

Legend for the BK4819 column: **same** = same fields and meaning; **differs** = the field layout or value tables differ (details on the page); **none** = not documented for the BK4819 (a reset value may exist). Vendor column: **yes** = fields defined in S0486, **reset only** = only a reset value is listed in S0486 p.38-40, **no** = not in S0486 at all (known from implementations only).

| Address | Name | BK4819 relation | Vendor-documented |
|---|---|---|---|
| [0x00](REG_00.md) | Soft reset and chip ID | differs | yes |
| [0x02](REG_02.md) | Interrupt status | same | yes |
| [0x03](REG_03.md) | Control register 03 (AF enable bit) | none | no |
| [0x05](REG_05.md) | Reserved (reset value only) | differs | reset only |
| [0x07](REG_07.md) | CTCSS / CDCSS frequency word | differs | yes |
| [0x08](REG_08.md) | CDCSS code word (23/24 bit Golay) | same | yes |
| [0x09](REG_09.md) | DTMF / SelCall symbol coefficient | same | yes |
| [0x0A](REG_0A.md) | GPIO input levels | same | yes |
| [0x0B](REG_0B.md) | DTMF code / FSK sync and CRC status | same | yes |
| [0x0C](REG_0C.md) | Receive status | differs | yes |
| [0x0D](REG_0D.md) | Frequency scan result (high) and busy flag | same | yes |
| [0x0E](REG_0E.md) | Frequency scan result (low) | same | yes |
| [0x10](REG_10.md) | RX AGC gain table entry 0 | same | yes |
| [0x11](REG_11.md) | RX AGC gain table entry 1 | same | yes |
| [0x12](REG_12.md) | RX AGC gain table entry 2 | same | yes |
| [0x13](REG_13.md) | RX AGC gain table entry 3 | same | yes |
| [0x14](REG_14.md) | RX AGC gain table entry -1 | same | yes |
| [0x15](REG_15.md) | Reserved (reset value only) | same | reset only |
| [0x16](REG_16.md) | Reserved (reset value only) | differs | reset only |
| [0x17](REG_17.md) | Reserved (reset value only) | differs | reset only |
| [0x18](REG_18.md) | Reserved / analogue trim | same | reset only |
| [0x19](REG_19.md) | MIC AGC control | same | yes |
| [0x1A](REG_1A.md) | Crystal regulator and current bias | differs | yes |
| [0x1B](REG_1B.md) | Reserved (reset value only) | same | reset only |
| [0x1C](REG_1C.md) | Undocumented tuning register 1C | same | reset only |
| [0x1D](REG_1D.md) | Undocumented tuning register 1D | differs | reset only |
| [0x1E](REG_1E.md) | Undocumented tuning register 1E | same | reset only |
| [0x1F](REG_1F.md) | PLL charge-pump bits | differs | yes |
| [0x20](REG_20.md) | Reserved (reset value only) | same | reset only |
| [0x21](REG_21.md) | DTMF / SelCall detector setting | same | reset only |
| [0x22](REG_22.md) | Reserved (reset value only) | same | reset only |
| [0x23](REG_23.md) | Reserved (reset value only) | same | reset only |
| [0x24](REG_24.md) | DTMF / SelCall enable and mode | same | yes |
| [0x25](REG_25.md) | Undocumented register 25 | same | reset only |
| [0x26](REG_26.md) | Reserved (reset value only) | differs | reset only |
| [0x27](REG_27.md) | Reserved (reset value only) | differs | reset only |
| [0x28](REG_28.md) | RX AF noise gate and HPF1 (DC filter) | differs | yes |
| [0x29](REG_29.md) | TX DC filter (HPF1) | differs | yes |
| [0x2A](REG_2A.md) | Noise gate time constant / demodulator profile | none | yes |
| [0x2B](REG_2B.md) | AF filter bypass bits | differs | yes |
| [0x2C](REG_2C.md) | Pre-emphasis gain and DRC | none | yes |
| [0x2D](REG_2D.md) | Reserved (reset value only) | differs | reset only |
| [0x2E](REG_2E.md) | CTCSS/CDCSS TX gain 2 | same | yes |
| [0x2F](REG_2F.md) | De-emphasis gain and TX soft limiter | none | yes |
| [0x30](REG_30.md) | Block enables / operating mode | same | yes |
| [0x31](REG_31.md) | Function enables (compander, VOX, scramble, AM) | same | yes |
| [0x32](REG_32.md) | Frequency scan control | same | yes |
| [0x33](REG_33.md) | GPIO output control | same | yes |
| [0x34](REG_34.md) | GPIO0-3 output type select | same | yes |
| [0x35](REG_35.md) | GPIO4-6 output type select | same | yes |
| [0x36](REG_36.md) | PA bias and gain | same | yes |
| [0x37](REG_37.md) | Regulator, crystal and band-gap control | differs | yes |
| [0x38](REG_38.md) | Frequency word, low 16 bits | same | yes |
| [0x39](REG_39.md) | Frequency word, high 16 bits | same | yes |
| [0x3A](REG_3A.md) | Undocumented register 3A | same | reset only |
| [0x3B](REG_3B.md) | Crystal frequency, low 16 bits | same | yes |
| [0x3C](REG_3C.md) | Crystal frequency, high 8 bits and mode | same | yes |
| [0x3D](REG_3D.md) | IF selection / baseband bypass | same | reset only |
| [0x3E](REG_3E.md) | Band-select threshold | same | yes |
| [0x3F](REG_3F.md) | Interrupt enables | same | yes |
| [0x40](REG_40.md) | RF TX deviation | same | yes |
| [0x41](REG_41.md) | Reserved (reset value only) | same | reset only |
| [0x42](REG_42.md) | Demodulator profile (FM/AM) | differs | reset only |
| [0x43](REG_43.md) | IF filter bandwidth and demodulator gain | differs | yes |
| [0x44](REG_44.md) | TX 300 Hz AF response coefficient (A) | same | yes |
| [0x45](REG_45.md) | TX 300 Hz AF response coefficient (B) | same | yes |
| [0x46](REG_46.md) | VOX open threshold | same | yes |
| [0x47](REG_47.md) | AF output select | same | yes |
| [0x48](REG_48.md) | AF RX gain | differs | yes |
| [0x49](REG_49.md) | RF AGC thresholds and LO selection | same | yes |
| [0x4A](REG_4A.md) | Undocumented register 4A | differs | reset only |
| [0x4B](REG_4B.md) | ALC control (BK4819 location) | differs | reset only |
| [0x4C](REG_4C.md) | Reserved (reset value only) | same | reset only |
| [0x4D](REG_4D.md) | Squelch close glitch threshold | same | yes |
| [0x4E](REG_4E.md) | Squelch delays and open glitch threshold | differs | yes |
| [0x4F](REG_4F.md) | Squelch noise thresholds | same | yes |
| [0x50](REG_50.md) | AF TX mute | differs | yes |
| [0x51](REG_51.md) | CTCSS/CDCSS control | same | yes |
| [0x52](REG_52.md) | CTCSS tail mode and detection thresholds | same | yes |
| [0x53](REG_53.md) | ALC time constant and detection frame | none | yes |
| [0x54](REG_54.md) | RX 300 Hz AF response coefficient (A) | same | yes |
| [0x55](REG_55.md) | RX 300 Hz AF response coefficient (B) | same | yes |
| [0x56](REG_56.md) | Reserved (FSK CRC polynomial?) | same | reset only |
| [0x57](REG_57.md) | Reserved (reset value only) | same | reset only |
| [0x58](REG_58.md) | FSK modem mode | differs | yes |
| [0x59](REG_59.md) | FSK FIFO and control | same | yes |
| [0x5A](REG_5A.md) | FSK sync bytes 0 and 1 | same | yes |
| [0x5B](REG_5B.md) | FSK sync bytes 2 and 3 | same | yes |
| [0x5C](REG_5C.md) | FSK CRC option | same | yes |
| [0x5D](REG_5D.md) | FSK data length | same | yes |
| [0x5E](REG_5E.md) | FSK FIFO thresholds | same | yes |
| [0x5F](REG_5F.md) | FSK word input/output | same | yes |
| [0x61](REG_61.md) | Signal-to-noise indicator | none | no |
| [0x62](REG_62.md) | Signal strength after RX ADC | none | yes |
| [0x63](REG_63.md) | Glitch count | same | yes |
| [0x64](REG_64.md) | Voice amplitude out | same | yes |
| [0x65](REG_65.md) | Ex-noise indicator | same | yes |
| [0x66](REG_66.md) | Adjacent channel relative power | none | yes |
| [0x67](REG_67.md) | RSSI | same | yes |
| [0x68](REG_68.md) | CTCSS scan result | differs | yes |
| [0x69](REG_69.md) | CDCSS scan result (high) | same | yes |
| [0x6A](REG_6A.md) | CDCSS scan result (low) | same | yes |
| [0x6D](REG_6D.md) | AFC frequency error indicator | none | no |
| [0x6E](REG_6E.md) | AF frequency counter | none | yes |
| [0x6F](REG_6F.md) | AF TX/RX input amplitude | differs | yes |
| [0x70](REG_70.md) | Tone generator enables and gains | same | yes |
| [0x71](REG_71.md) | Tone 1 / scramble frequency word | same | yes |
| [0x72](REG_72.md) | Tone 2 / FSK frequency word | same | yes |
| [0x73](REG_73.md) | AFC control | same | yes |
| [0x74](REG_74.md) | TX 3000 Hz AF response coefficient | same | yes |
| [0x75](REG_75.md) | RX 3000 Hz AF response coefficient | same | yes |
| [0x76](REG_76.md) | Reserved (reset value only) | differs | reset only |
| [0x77](REG_77.md) | Squelch mode select (by BK4819 analogy) | same | reset only |
| [0x78](REG_78.md) | Squelch RSSI thresholds | same | yes |
| [0x79](REG_79.md) | VOX interval and close threshold | same | yes |
| [0x7A](REG_7A.md) | VOX close delay | same | yes |
| [0x7B](REG_7B.md) | RSSI table (A) | same | yes |
| [0x7C](REG_7C.md) | RSSI table (B) | same | yes |
| [0x7D](REG_7D.md) | MIC sensitivity and ALC disable | differs | yes |
| [0x7E](REG_7E.md) | AGC fix mode and DC filter bandwidth | same | yes |

## Addresses without a page

No BK4829 source describes, reset-lists or writes these addresses: 0x01, 0x04, 0x06, 0x0F, 0x60, 0x7F (and the vendor table stops at 0x7F). Only 0x03 has a page among the low addresses because the vendor REG_47 text refers to it. The vendor default table prints no value for 0x01-0x04, 0x06-0x0F, 0x5F-0x6F and 0x7F [S0486 p.38-40].

## Notes on the sources

- The vendor table S0486 is a separate document from the BK4819 manual: it differs in REG_28, REG_29, REG_37, REG_43, REG_48, REG_4E, REG_7D and in the reset values of 24 registers (see the page headers). A discussion claiming the table is the BK4819 one relabelled [S0429] is not supported by the comparison.
- The mentanah register header [S0532 App/driver/bk4829-regs.h] defines the same 89 register addresses as S0486 (237 field blocks against 250 distinct (register, bit-range) rows in the vendor table: the header splits CTC/CDCSS/DTMF/AGC words into sub-fields and has no block for 20 whole-word rows); its reset values cover only the documented bits. Mismatches against S0486 are listed in the conflicts file.
- Several registers carry an internal inconsistency in S0486 between the field table and the full-word default table (REG_1F, REG_2A, REG_2E, REG_48, REG_53, REG_5E); each page states both values.
- A "full BK4829 register map" .docx circulating in firmware repositories is not a source here.

See also (source conflicts): [C053](../../conflicts.md#c053) BK4829 vendor reset values: field table vs full-word default table; [C057](../../conflicts.md#c057) "BK4829 Registers Table is the BK4819 table relabelled".
