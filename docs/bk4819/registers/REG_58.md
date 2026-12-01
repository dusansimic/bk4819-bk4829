---
reg: 0x58
chip: bk4819
name: FSK mode and enable
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_58: FSK TX/RX mode, RX gain, preamble type, RX bandwidth, enable

Selects the FSK/FFSK TX and RX modes, RX gain, preamble byte pattern, RX filter bandwidth and enables the FSK modem. Reset 0x0000 [S0466 p.26] DS. FSK rate shares REG_72 (Tone2) [S0463 p.17].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:13 | FSK_TX_MODE | RW | 000 | 000 = FSK 1.2k and 2.4k TX, 001 = FFSK 1.2k/1.8k TX, 011 = FFSK 1.2k/2.4k TX, 101 = NOAA SAME TX | DS | [S0466 p.20] |
| 12:10 | FSK_RX_MODE | RW | 000 | 000 = FSK 1.2k, FSK 2.4k RX and NOAA SAME RX, 111 = FFSK 1.2k/1.8k RX, 100 = FFSK 1.2k/2.4k RX | DS | [S0466 p.20] |
| 9:8 | FSK_RX_GAIN | RW | 00 | FSK RX gain (no scale given) | DS | [S0466 p.20] |
| 7:6 | FSK_EN_PAIR | RW | 00 | 11 = FSK enable, 00 = FSK disable. S0471 states "it must be set to 11". Missing from S0454 | DS | [S0466 p.20], [S0471 p.12], [S0463 p.17] |
| 5:4 | PREAMBLE_TYPE | RW | 00 | 11 = 0xAA, 10 = 0x55, 00 = 0xAA or 0x55 depending on the MSB of Sync Byte 0 | DS | [S0466 p.20] |
| 3:1 | FSK_RX_BW | RW | 000 | 100 = FSK 2.4k and FFSK 1.2k/2.4k, 000 = FSK 1.2k, 001 = FFSK 1.2k/1.8k, 010 = NOAA SAME RX | DS | [S0466 p.20] |
| 0 | FSK_EN | RW | 0 | 1 = enable FSK, 0 = disable | DS | [S0466 p.20] |

Both bit 0 and bits 7:6 = 11 are set in every working firmware sequence; a stock-derived note states "REG_58<7:6> = 11 in every armel and stock FSK use (0x00C1, 0x37C3)" [S0068 core/drivers/bk4819.c#L215] SINGLE.

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x00C1 | FSK 1.2 kbps (aircopy): enable, RX BW 1.2k, preamble by sync MSB, gain 0, modes 000 | MULTI | [S0001 driver/bk4819.c#L499], [S0086 src/bk_fsk.c#L24] |
| 0x00C9 | FSK 2.4 kbps: RX BW code 100 (together with REG_72 doubled) | MULTI | [S0086 src/bk_fsk.c#L21], [S0084 crates/ferrite-core/src/fskbench.rs#L12] |
| 0x37C3 | "Fake roger" / stock FSK tone: TX mode 001 (FFSK 1.2k/1.8k), RX mode 101 (not documented by vendor), RX gain 3, enable, RX BW 001 | MULTI | [S0001 driver/bk4819.c#L914], [S0225 driver/bk4819.c#L429], [S0070 docs/bk4819-regwrites.md#L213] |
| 0x3C03 | MDC1200 TX: FFSK 1.2k/1.8k TX (001), RX mode 111, BW 001, enable; no bits 7:6 | SINGLE | [S0068 docs/research/11-mdc1200-uvk5-firmwares.md#L80] |
| 0x3F03 | MDC1200 RX: RX gain 3 added (0x3C03 \| 0x300) | MULTI | [S0128 driver/bk4819.c#L2279], [S0068 docs/research/11-mdc1200-uvk5-firmwares.md#L105] |
| 0x0000 | FSK disable | MULTI | [S0001 driver/bk4819.c#L933], [S0086 src/bk_fsk.c#L33], [S0070 docs/bk4819-regwrites.md#L214] |
| 0x70C9 | BK4829 test of FFSK 1.2k/2.4k TX mode 011: reported "nothing transmitted" | SINGLE | [S0005 App/driver/bk4829.c#L1103] |

## Notes

- The tsujamin fork names RX bandwidth a 2-bit mask at bit 1 while vendor uses 3 bits (code 100 = 2.4k), and defines a not-in-vendor RX mode 101 as "unknown" [S0541 driver/bk4819-regs.h#L363-L393] SINGLE.
- Companion registers: [REG_59](REG_59.md) (control), [REG_5A](REG_5A.md)/[REG_5B](REG_5B.md) (sync), [REG_5C](REG_5C.md) (CRC), [REG_5D](REG_5D.md) (length), [REG_5E](REG_5E.md), [REG_5F](REG_5F.md) (FIFO), [REG_70](REG_70.md)/[REG_72](REG_72.md) (tone2/baud). FSK frame: preamble 1-16 bytes, 2 or 4 sync bytes, data, optional 2-byte CRC [S0463 p.17].
- Same field list on BK4829 except no <7:6> line in the BK4829 table [S0486 p.31].

See also (source conflicts): [C028](../../conflicts.md#c028) REG_58 <7:6> FSK enable field; [C029](../../conflicts.md#c029) FSK RX mode code for FFSK 1.2k/1.8k and APRS; [C059](../../conflicts.md#c059) Hermes (S0169) and Ferrite (S0084) internal arithmetic errors.
