---
reg: 0x08
chip: bk4829
name: CDCSS code word (23/24 bit Golay)
access: RW
reset: unknown
documented_by_vendor: true
---

# REG_08: CDCSS code word (23/24 bit Golay)

Receives and transmits the CDCSS (DCS) code word in two 12-bit halves: bit 15 selects which half the written value goes to (1 = high 12 bits, 0 = low 12 bits), bits 11:0 carry the half [S0486 p.5]. Drivers write the low half first (bit 15 clear), then the high half with bit 15 set [S0005 App/driver/bk4829.c#L530], [S0005 App/driver/bk4829.c#L531], [S0084 drivers/bk4829/src/lib.rs#L527-L528], [S0046 openocd/fw_annotated.c#L19541], [S0046 openocd/fw_annotated.c#L19542].

BK4819 equivalent: same ([REG_08](../../bk4819/registers/REG_08.md)). Identical definition [S0466 p.5].

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15 | HALF_SELECT | RW | - | 1 = write targets the high 12 bits of the code word, 0 = the low 12 bits | DS | [S0486 p.5] |
| 11:0 | CODE_HALF | RW | - | 12-bit half of the 23-bit (or 24-bit, see REG_51 bit 11) code word | DS | [S0486 p.5] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- The code word is the 23-bit Golay (23,12) word: octal code in bits 8:0 with fixed bits 11:9 = 100b, then 11 parity bits; generator constant 0xC75 [S0084 drivers/bk4829/src/lib.rs#L286-L302]. An inverted DCS code is sent by clearing REG_51 bit 13 with the same word, see REG_51. SINGLE
- Receive and transmit use the same register order: REG_07 bit-rate word, REG_51 mode bits, then the two REG_08 writes [S0084 drivers/bk4829/src/lib.rs#L524-L529]. SINGLE

