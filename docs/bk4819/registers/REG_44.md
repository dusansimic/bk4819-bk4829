---
reg: 0x44
chip: bk4819
name: TX 300 Hz AF response coefficient (part 1)
access: RW
reset: 0x9009
documented_by_vendor: true
---

# REG_44: TX 300 Hz AF response coefficient 1

First of two 16-bit coefficients (with REG_45) shaping the 300 Hz TX audio response; reset 0x9009 [S0466 p.17][S0466 p.25] DS. The vendor reference code adjusts it together with REG_45 through a dB-indexed table [S0086 src/bk_driver.c#L395-L545]. Mirror registers: REG_54/REG_55 (RX 300 Hz), REG_74 (TX 3 kHz), REG_75 (RX 3 kHz).

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:0 | TX_AF_300HZ_A | RW | 0x9009 | 300 Hz AF response coefficient for TX | DS | [S0466 p.17] |

## Values used in practice (REG_44 / REG_45 pairs)

Vendor demo table (dB step in the 300 Hz response; "default" is the demo's own 0 dB point, not the reset value):

| Adjustment | REG_44 | REG_45 | Conf. | Sources |
|---|---|---|---|---|
| +4 dB | 0x8908 | 0x3779 | MULTI | [S0086 src/bk_driver.c#L471-L510], [S0225 driver/bk4819.c#L254-L262] |
| +3 dB | 0x8A96 | 0x3606 | MULTI | same |
| +2 dB | 0x8AED | 0x35E1 | MULTI | same |
| +1 dB | 0x8BD7 | 0x3507 | MULTI | same |
| 0 dB (demo default) | 0x8BE3 | 0x352D | MULTI | same |
| -1 dB | 0x8DDE | 0x335A | MULTI | same |
| -2 dB | 0x8EB3 | 0x32BA | MULTI | same |
| -3 dB | 0x8F88 | 0x3201 | MULTI | same |

The numbers are the same decimal pairs as the RT-890 table (e.g. 35799/13575 = 0x8BD7/0x3507) [S0225 driver/bk4819.c#L254-L262]; an RT-1000 firmware repeats them as 8-entry arrays [S0065 firmware/src/bk4819.c#L66-L67].

K5 family comment table (relative to the reset value, never active code): +4 dB 0x8D8F/0x3359, +3 0x8ED8/0x3232, +2 0x8F46/0x31E7, +1 0x8F90/0x31F3, 0 dB 0x9009/0x31A9, -1 0x91C1/0x3040, -2 0x920B/0x3010, -3 0x935A/0x2EFF [S0002 functions.c#L324-L342] SINGLE.

Stock RT-470X init writes REG_44 = 0x8F88 and REG_45 = 0x3201 (the -3 dB pair above) [S0070 docs/bk4819-regwrites.md#L170-L174] SINGLE. Reset-value pair 0x9009/0x31A9 is what the K5 family and the BK4829 K1 firmware write for the RX side [S0005 App/radio.c#L121-L122].

## Notes

- CONFLICT ([C024](../../conflicts.md#c024)): the vendor reset value pair (0x9009/0x31A9) is not the "0 dB" row of the vendor demo table (0x8BE3/0x352D); and the two dB tables (demo vs K5 comments) have different baselines. See conflicts.
- Application note describes the adjustment as -1 to +4 dB per band [S0463 p.9] DS.
- The Chinese application note defines its audio-response helper with a transmit/receive flag, a 3 kHz/300 Hz flag and a -1 to +4 dB argument (for example +2 dB at 300 Hz on TX, -3 dB at 3 kHz on RX). [S0453 p.5] DS
