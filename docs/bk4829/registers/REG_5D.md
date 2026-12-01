---
reg: 0x5D
chip: bk4829
name: FSK data length
access: RW
reset: 0x0F00
documented_by_vendor: true
---

# REG_5D: FSK data length

Packet length in bytes minus one, split across the register: bits 15:8 = low 8 bits, bits 7:5 = high 3 bits (11 bits in all, up to 2048 bytes); for example 0xF means 16 bytes [S0486 p.33]. Reset 0x0F00 [S0486 p.39]. A Rust driver writes ((n-1) and 0xFF) << 8 | ((n-1) >> 8 and 7) << 5 [S0084 drivers/bk4829/src/lib.rs#L595-L596].

BK4819 equivalent: same ([REG_5D](../../bk4819/registers/REG_5D.md)). Identical definition and reset value [S0466 p.21].

Reset value (whole word): 0x0F00 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:8 | FSK_LEN_LO | RW | 0x0F | FSK Data Length(Byte) Low 8bits(Total 11 bits). For example, 0xF means 16 bytes length. | DS | [S0486 p.33] |
| 7:5 | FSK_LEN_HI | RW | 0 | FSK Data Length(Byte) High 3bits(Total 11 bits). | DS | [S0486 p.33] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x4700 | 72-byte AirCopy frame (0x47 + 1) | MULTI | [S0005 App/driver/bk4829.c#L1115], [S0046 openocd/fw_annotated.c#L19066] |
| 0x0D00 | K1 stock second FSK path: 3328 decimal = 0x0D00 | SINGLE | [S0046 openocd/fw_annotated.c#L19934] |
| 0x1B00 | RT-950 Pro driver (S0096) value | SINGLE | [S0096 src/drivers/bk4829.c#L385] |

## Notes

- Wording in the K1 AirCopy path: the frame is 0xABCD + 2-byte length + 64 byte payload + 2 byte CRC + 0xDCBA = 72 bytes [S0005 App/driver/bk4829.c#L1111-L1115]. SINGLE

See also (source conflicts): [C030](../../conflicts.md#c030) REG_5D length convention (N or N-1).
