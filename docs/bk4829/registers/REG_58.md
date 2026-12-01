---
reg: 0x58
chip: bk4829
name: FSK modem mode
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_58: FSK modem mode

FSK modem configuration [S0486 p.31-32]: bits 15:13 TX mode (000 = FSK 1.2K and 2.4K, 001 = FFSK 1200/1800, 011 = FFSK 1200/2400, 101 = NOAA SAME), bits 12:10 RX mode (000 = FSK 1.2K, FSK 2.4K and NOAA SAME, 111 = FFSK 1200/1800, 100 = FFSK 1200/2400), bits 9:8 RX gain, bits 5:4 preamble type (11 = 0xAA, 10 = 0x55, 00 = 0xAA or 0x55 following the MSB of sync byte 0), bits 3:1 RX bandwidth (100 = FSK 2.4K and FFSK 1200/2400, 000 = FSK 1.2K, 001 = FFSK 1200/1800, 010 = NOAA SAME), bit 0 FSK enable. Reset 0x0000 [S0486 p.39].

BK4819 equivalent: differs (see below) ([REG_58](../../bk4819/registers/REG_58.md)). The BK4819 document additionally lists bits 7:6 as an alias FSK enable (11 = enable) [S0466 p.20]; the BK4829 table does not, although every firmware sets both bits 7:6 and 0 (e.g. 0x00C1).

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:13 | FSK_TX_MODE | RW | 0 | FSK Tx Mode Selection. 000 for FSK1.2K and FSK2.4K Tx; 001 for FFSK1200/1800 Tx; 011 for FFSK1200/2400 Tx; 101 for NOAA SAME Tx | DS | [S0486 p.31] |
| 12:10 | FSK_RX_MODE | RW | 0 | FSK Rx Mode Selection. 000 for FSK1.2K, FSK2.4K Rx and NOAA SAME Rx; 111 for FFSK1200/1800 Rx; 100 for FFSK1200/2400 Rx; | DS | [S0486 p.31] |
| 9:8 | FSK_RX_GAIN | RW | 0 | FSK Rx Gain. | DS | [S0486 p.31] |
| 5:4 | FSK_PREAMBLE_TYPE | RW | 0 | FSK Preamble Type Selection. 11=0xAA; 10=0x55; 00=0xAA or 0x55 due to the MSB of FSK Sync Byte 0. | DS | [S0486 p.31] |
| 3:1 | FSK_RX_BW | RW | 0 | FSK Rx Band Width Setting. 100 for FSK 2.4K and FFSK1200/2400; 000 for FSK 1.2K; 001 for FFSK1200/1800; 010 for NOAA SAME Rx | DS | [S0486 p.31] |
| 0 | FSK_EN | RW | 0 | FSK Enable. 1=Enable; 0=Disable. | DS | [S0486 p.32] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x00C1 | 1200 baud FSK TX and RX (K1 AirCopy): enable, 1.2K RX bandwidth, preamble 0xAA/0x55 | MULTI | [S0005 App/driver/bk4829.c#L1112], [S0046 openocd/fw_annotated.c#L19064] |
| 0x37C3 | K1 stock TX word (FFSK/FSK variant): TX mode 001, RX mode 101 ..., enable | SINGLE | [S0046 openocd/fw_annotated.c#L19931] |
| 0x00C8 / 0x3FC2 | RT-950 Pro stock: FSK 2.4K (bits 3:1 = 100) / FFSK 1200/1800 with RX gain 3; the driver sets bit 0 | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L260-L263], [S0084 drivers/bk4829/src/lib.rs#L589] |
| 0x00E9 | Direct 2-FSK RX at 2400 baud, preamble 0x55: worked with REG_72 = 0x60CB and RX HPF off | SINGLE | [S0438] |
| 0x0000 | Modem off | MULTI | [S0005 App/driver/bk4829.c#L1831], [S0046 openocd/fw_annotated.c#L19931], [S0084 drivers/bk4829/src/lib.rs#L660-L662] |

## Notes

- K1 armel records that 2.4 kbaud FSK/FFSK attempts failed there (0x60CA tone word, 0x70C9) and that Beken application notes call for proprietary macros for the 2400 variants [S0005 App/driver/bk4829.c#L1099-L1106]; Ferrite's RT-950 Pro driver and a SoTTo port do run 2400-baud FSK with the stock values [S0084 drivers/bk4829/src/lib.rs#L258-L260], [S0438]. CONFLICT (see [C040](../../conflicts.md#c040), topic "FSK 2400 on BK4829")
- Turn-off order: REG_70 = 0 then REG_58 = 0 [S0084 drivers/bk4829/src/lib.rs#L659-L663]. SINGLE

See also (source conflicts): [C028](../../conflicts.md#c028) REG_58 <7:6> FSK enable field.
