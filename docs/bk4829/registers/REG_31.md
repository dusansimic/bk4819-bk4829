---
reg: 0x31
chip: bk4829
name: Function enables (compander, VOX, scramble, AM)
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_31: Function enables (compander, VOX, scramble, AM)

Bit 3 enables the compander, bit 2 enables VOX detection, bit 1 enables the voice scrambler [S0486 p.15]. Bit 0 is not described by the vendor but every examined driver uses it as the AM-demodulator enable (set for AM, cleared for FM): [S0005 App/radio.c#L1159], [S0095 v7/board/bk4829.c#L317], [S0084 drivers/bk4829/src/lib.rs#L636], [S0129 src/drivers/bk48x9/bk4829.c#L156]. Reset 0x0000 [S0486 p.39].

BK4819 equivalent: same ([REG_31](../../bk4819/registers/REG_31.md)). Same three documented bits [S0466 p.10].

Reset value (whole word): 0x0000 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 3 | COMPANDER_EN | RW | 0 | Enable Compander Function. 1= Enable; 0=Disable | DS | [S0486 p.15] |
| 2 | VOX_EN | RW | 0 | Enable VOX detection. 1=Enable; 0=Disable | DS | [S0486 p.15] |
| 1 | SCRAMBLE_EN | RW | 0 | Enable Scramble Function. 1=Enable; 0=Disable | DS | [S0486 p.15] |
| 0 | AM_DEMOD_EN | RW | 0 | AM demodulator enable (1 = AM, 0 = FM). Not in the vendor table | MULTI | [S0005 App/radio.c#L1159], [S0095 v7/board/bk4829.c#L317], [S0084 drivers/bk4829/src/lib.rs#L636] |

## Values used in practice

No implementation among the examined sources writes this register with a constant value.

## Notes

- On the BK4829 the compander is switched only by bit 3; the BK4819 expander/compressor ratio tables in REG_28/29 do not exist here [S0274 App/driver/bk4829.c#L936-L941]. SINGLE
- VOX setup order: REG_46 (open threshold), REG_79 (close threshold plus interval), REG_7A, then set REG_31 bit 2 [S0005 App/driver/bk4829.c#L622], [S0005 App/driver/bk4829.c#L625], [S0005 App/driver/bk4829.c#L628], [S0005 App/driver/bk4829.c#L631]. MULTI (S0005, S0095 [S0095 v7/board/bk4829.c#L613-L616], S0046 [S0046 openocd/fw_annotated.c#L19104])
- Scramble on/off: bit 1 toggled with REG_71 as scramble frequency word [S0005 App/driver/bk4829.c#L920]. SINGLE

See also (source conflicts): [C062](../../conflicts.md#c062) Scrambler register recipe on RT-950 Pro (S0096).
