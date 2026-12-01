---
reg: 0x5E
chip: bk4829
name: FSK FIFO thresholds
access: RW
reset: 0x3044
documented_by_vendor: true
---

# REG_5E: FSK FIFO thresholds

Bits 9:3 = TX FIFO almost-empty threshold (FIFO holds 128 words), bits 2:0 = RX FIFO almost-full threshold (FIFO holds 8 words) [S0486 p.33]. Reset 0x3044 [S0486 p.39]. K1 and RT-950 Pro firmware write 0x3204 (TX threshold 64, RX threshold 4) [S0005 App/driver/bk4829.c#L1116], [S0046 openocd/fw_annotated.c#L19067].

BK4819 equivalent: same ([REG_5E](../../bk4819/registers/REG_5E.md)). Same field definition [S0466 p.21]; reset differs (BK4819 0x3204 is the word the vendor field values describe). Reset differs: BK4829 0x3044 [S0486 p.39] vs BK4819 0x3204 [S0466 p.26].

Reset value (whole word): 0x3044 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 9:3 | FSK_TX_FIFO_AE_THR | RW | 0x40 (64) | FSK Tx FIFO (Total 128 Words) Almost Empty Threshold. | DS | [S0486 p.33] |
| 2:0 | FSK_RX_FIFO_AF_THR | RW | 4 | FSK Rx FIFO (Total 8 Words) Almost Full Threshold. | DS | [S0486 p.33] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3204 | `BK4819_SetupAircopy` | MULTI | [S0005 App/driver/bk4829.c#L1116], [S0046 openocd/fw_annotated.c#L19067] |

## Notes

- The vendor field defaults (TX threshold 64, RX threshold 4) match the BK4819 word default 0x3204 [S0466 p.26]; the BK4829 word default 0x3044 has TX threshold 8. INFER
- Reset inconsistency inside the vendor document: the field table gives bits 9:3 a reset of 0x40, but the full-word default table implies 0x8 for the same bits [S0486 p.33], [S0486 p.39]. CONFLICT (see [C053](../../conflicts.md#c053), topic "REG_5E reset").

