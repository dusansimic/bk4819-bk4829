---
reg: 0x5C
chip: bk4829
name: FSK CRC option
access: RW
reset: 0x56F9
documented_by_vendor: true
---

# REG_5C: FSK CRC option

Bit 6 enables the hardware CRC (1 = enable) [S0486 p.33]. Reset 0x56F9 [S0486 p.39]. K1 AirCopy writes 0x5665 (CRC on); clearing bit 6 (0x5625) switches it off [S0005 App/driver/bk4829.c#L1114], [S0046 openocd/fw_annotated.c#L19065], [S0436]. Other bits are undocumented and are kept as the firmware's value.

BK4819 equivalent: same ([REG_5C](../../bk4819/registers/REG_5C.md)). Identical definition and reset value [S0466 p.21].

Reset value (whole word): 0x56F9 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 6 | FSK_CRC_EN | RW | 1 | CRC Option Enable. 1=Enable; 0=Disable. | DS | [S0486 p.33] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0xAA30 | K1 stock value in a second FSK path | SINGLE | [S0046 openocd/fw_annotated.c#L19939] |
| 0x5665 | `BK4819_SetupAircopy` | MULTI | [S0005 App/driver/bk4829.c#L1114], [S0046 openocd/fw_annotated.c#L19065] |
| 0xA730 | `bk4829_audio_filter_config` | SINGLE | [S0096 src/drivers/bk4829.c#L390] |
| 0xAA30 | stock firmware write | SINGLE | [S0046 openocd/fw_annotated.c#L19939] |

## Notes

- Bit 6 is cleared for POCSAG, which has its own BCH error correction [S0436]. SINGLE
- The Rust driver passes the whole word through its FSK settings and notes that only bit 6 is documented [S0084 drivers/bk4829/src/lib.rs#L248-L250]. SINGLE

