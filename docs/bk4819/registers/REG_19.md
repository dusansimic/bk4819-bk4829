---
reg: 0x19
chip: bk4819
name: Microphone AGC disable
access: RW
reset: 0x9041
documented_by_vendor: true
---

# REG_19: Microphone PGA automatic gain control (MIC AGC) disable

Bit 15 turns the automatic gain control of the microphone PGA off (1) or on (0). The vendor says it must be disabled for the digital-radio (DMR) use case, together with the AF level controller ALC (REG_4B bit 5). The reset value is 0x9041, i.e. the AGC is disabled after reset. [S0466 p.7] [S0463 p.27] [S0466 p.25]

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | MIC_AGC_DISABLE | RW | 1 | 1 = MIC AGC disabled, 0 = enabled | DS | [S0466 p.7], [S0463 p.27] |
| 14:0 | (undocumented) | RW | 0x1041 | reset 0x1041 in these bits (bit 12, bit 6, bit 0 set); firmwares preserve this value | DS | [S0466 p.25] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x1041 (bit 15 = 0: MIC AGC enabled) | init write of the DualTachyon lineage; the comment in later forks reads "<15> MIC AGC 1 = disable 0 = enable" | MULTI | [S0001 driver/bk4819.c#L44], [S0003 driver/bk4819.c#L66], [S0040 bk4819/src/registers.rs#L368-L399], [S0116 cross/rquansheng/src/bk4819/driver.rs#L139-L145] |
| 0x1041 (INFER, computed) | the stock Quansheng UV-K5 decompile writes REG_19 from a literal; the same literal + 0x2A is written to REG_09 as 0x106B, so the literal is 0x1041 | INFER | [S0086 src/bk4819_ll.c#L92-L96] |
| not written (stays 0x9041, AGC off) | stock RT-470X, Talkpod, A36Plus, TD-H3: REG_19 is not touched | MULTI | [S0070 docs/bk4819.md#L91], [S0125 fw/bk4819.c#L157] |
| read, then set bit 15 (disable) | RT-1000 AM transmit; digital TX profile of a C62 firmware | SINGLE | [S0065 firmware/src/radio.c#L231], [S0157 drivers/bk4819/radio.c#L42] |

## Notes

- Reading the registers: DualTachyon-lineage firmware is the only family that deliberately enables MIC AGC; stock firmwares of other radios leave it disabled, which is the chip default. Which is "stock" for the UV-K5 itself rests only on the decompile inference above.
- The TRM instruction to also disable ALC refers to REG_4B (K2b). [S0463 p.27]

See also (source conflicts): [C019](../../conflicts.md#c019) REG_19 MIC AGC at init.
