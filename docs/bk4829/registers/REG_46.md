---
reg: 0x46
chip: bk4829
name: VOX open threshold
access: RW
reset: 0xA050
documented_by_vendor: true
---

# REG_46: VOX open threshold

Bits 10:0 set the voice-amplitude threshold at which VOX goes active [S0486 p.26]. Reset 0xA050 (threshold 0x50) [S0486 p.38]. Firmware writes the upper bits as 0x6000 (stock, UV-K10 Pro) or 0xA000 (armel K1) together with the threshold: [S0005 App/driver/bk4829.c#L622], [S0095 v7/board/bk4829.c#L613], [S0046 openocd/fw_annotated.c#L19103]; start-up value 0x600A [S0005 App/driver/bk4829.c#L194], [S0046 openocd/fw_annotated.c#L19434].

BK4819 equivalent: same ([REG_46](../../bk4819/registers/REG_46.md)). Identical definition and reset value [S0466 p.17].

Reset value (whole word): 0xA050 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 10:0 | VOX_OPEN_THR | RW | 0x50 | Voice Amplitude Threshold for VOX=1 detect | DS | [S0486 p.26] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6050 | RT-950 Pro stock start-up value | SINGLE | [S0096 src/drivers/bk4829.c#L216], [S0084 drivers/bk4829/src/lib.rs#L126] |
| 0x600A | `BK4819_Init`, `bk4829_probe` | MULTI | [S0005 App/driver/bk4829.c#L194], [S0046 openocd/fw_annotated.c#L19434], [S0095 v7/board/bk4829.c#L204] |
| 0x6050 | start-up init table | MULTI | [S0096 src/drivers/bk4829.c#L216], [S0084 drivers/bk4829/src/lib.rs#L126] |

## Notes

- Bits 15:11 are not described by the vendor; the writers differ only in this area (0x6000 prefix in stock and UV-K10 Pro, 0xA000 in armel K1). INFER
- The close threshold and the detection interval live in REG_79, the delay in REG_7A. DS

