---
reg: 0x40
chip: bk4829
name: RF TX deviation
access: RW
reset: 0x34D0
documented_by_vendor: true
---

# REG_40: RF TX deviation

Bit 12 enables the RF TX deviation and bits 11:0 tune it (0 = minimum, 0xFFF = maximum) for in-band and sub-audio signals alike [S0486 p.23]. Reset 0x34D0 [S0486 p.38].

BK4819 equivalent: same ([REG_40](../../bk4819/registers/REG_40.md)). Identical definition and reset value [S0466 p.16]; the same numeric value gives about half the deviation on the BK4829 [S0436].

Reset value (whole word): 0x34D0 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 12 | TX_DEVIATION_EN | RW | 1 | Enable RF Tx Deviation. 1=Enable; 0=Disable | DS | [S0486 p.23] |
| 11:0 | TX_DEVIATION | RW | 0x4D0 | RF Tx Deviation Tuning (Apply for both in-band signal and sub-audio signal). 0=min; 0xFFF=max | DS | [S0486 p.23] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x3516 | K1 start-up value (bit 13 and bit 12 set, tuning 0x516) | MULTI | [S0005 App/driver/bk4829.c#L151], [S0046 openocd/fw_annotated.c#L19402], [S0129 src/drivers/bk48x9/bk4829.c#L147] |
| (REG_40 and 0xF000) + 0x4D2 / 0x050A / 0x043C | RT-950 Pro stock: 0x4D2 at start-up, 0x050A at every key-up, 0x043C while an internal tone is sent; top four bits kept (read-modify-write) | SINGLE | [S0084 drivers/bk4829/src/lib.rs#L131], [S0084 drivers/bk4829/src/tx.rs#L16], [S0084 drivers/bk4829/src/tx.rs#L32], [S0083 manual/16-tones.md#L63] |
| 0x1470 -> 0x19FC | POCSAG over FSK: 0x1470 (a BK4819 value) gave about +-2 kHz on a BK4829, 0x19FC about +-4 kHz | SINGLE | [S0436] |
| (REG_40 and 0xF000) + 0x043C | A kernel driver clamps the deviation to 0x043C while its internal tone generator is active (1750 Hz, DTMF, roger bursts) so narrowband repeaters are not over-deviated | SINGLE | [S0170 src/drivers/src/bk4829.rs#L1421-L1427] |

## Notes

- Tone deviation measured on the RT-950 Pro: 0x050A gives 1.82 kHz at 800 Hz, 3.04 kHz at 1200 Hz, 4.30 kHz at 2475 Hz; 0x043C is 0.595 of 0x050A [S0084 drivers/bk4829/src/tx.rs#L28-L32]. SINGLE

See also (source conflicts): [C047](../../conflicts.md#c047) REG_40 deviation constants.
