---
reg: 0x2B
chip: bk4829
name: AF filter bypass bits
access: RW
reset: 0x0000
documented_by_vendor: true
---

# REG_2B: AF filter bypass bits

Disables individual AF filters: RX path bit 10 = HPF 300 Hz, bit 9 = LPF 3 kHz, bit 8 = de-emphasis; TX path bit 2 = HPF 300 Hz, bit 1 = LPF1, bit 0 = pre-emphasis; each bit 1 disables, 0 enables [S0486 p.11-12]. Reset 0x0000 [S0486 p.38].

BK4819 equivalent: differs (see below) ([REG_2B](../../bk4819/registers/REG_2B.md)). Same six disable bits; the BK4819 document also lists bits 15 and 14 (CTCSS/CDCSS DC cancellation and AF DC cancellation enables, both reset 1) [S0466 p.8], which the BK4829 table omits. Reset differs: BK4829 0x0000 [S0486 p.38] vs BK4819 0xC000 [S0466 p.25].

Reset value (whole word): 0x0000 [S0486 p.38] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 10 | DIS_AF_RX_HPF300_FILT | RW | 0 | Disable AF Rx HPF300 filter. 0=Enable; 1=Disable | DS | [S0486 p.11] |
| 9 | DIS_AF_RX_LPF3K_FILT | RW | 0 | Disable AF Rx LPF3K filter. 0=Enable; 1=Disable | DS | [S0486 p.11] |
| 8 | DIS_AF_RX_DE_EMPHASIS | RW | 0 | Disable AF Rx de-emphasis filter. 0=Enable; 1=Disable | DS | [S0486 p.11] |
| 2 | DIS_AF_TX_HPF300_FILT | RW | 0 | Disable AF Tx HPF300 filter. 0=Enable; 1=Disable | DS | [S0486 p.12] |
| 1 | DIS_AF_TX_LPF1_FILT | RW | 0 | Disable AF Tx LPF1 filter. 0=Enable; 1=Disable | DS | [S0486 p.12] |
| 0 | DIS_AF_TX_PRE_EMPHASIS | RW | 0 | Disable AF Tx pre-emphasis filter. 0=Enable; 1=Disable | DS | [S0486 p.12] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x0000 | `BK4819_DisableScramble`, `RADIO_SetModulation`, `BK48X9_ConfigureDemodulator` (+2 more) | MULTI | [S0005 App/driver/bk4829.c#L914], [S0046 openocd/fw_annotated.c#L19124], [S0096 src/drivers/bk4829.c#L773], [S0095 v7/board/bk4829.c#L312] |
| 0x0400 | `set_demodulator` | MULTI | [S0046 openocd/fw_annotated.c#L19034], [S0095 v7/board/bk4829.c#L319] |
| 0x0500 | `bk4829_scrambler_enable` | SINGLE | [S0096 src/drivers/bk4829.c#L762] |

## Notes

- FM voice receive: 0x0000 (all filters on) [S0005 App/radio.c#L1181], [S0129 src/drivers/bk48x9/bk4829.c#L160], [S0095 v7/board/bk4829.c#L312]. MULTI
- AM receive: K1 stock and the UV-K10 Pro firmware write 0x0400 (only the RX HPF300 disabled) [S0046 openocd/fw_annotated.c#L19034], [S0095 v7/board/bk4829.c#L319]; RT-950 Pro stock-derived code writes 0x0500 (HPF300 and de-emphasis disabled, LPF 3 kHz on) [S0084 drivers/bk4829/src/lib.rs#L634], [S0096 src/drivers/bk4829.c#L762]. The 0x0500 value is also used for data-mode FM receive [S0083 manual/25-aprs.md#L196]. CONFLICT (see [C046](../../conflicts.md#c046), topic "AM profile REG_2B")
- User-tested audio profiles on the K1: 0x000 classic, 0x300 (HPF on, LPF and de-emphasis off) brighter, 0x400, 0x500 fuller bass; 0x700 sounds best but leaks CTCSS; one user prefers 0x706 [S0005 App/radio.c#L63-L74], [S0431]. SINGLE
- Entering the firmware's bypass mode sets all six bits, entering RAW sets bits 10:8 and clears bits 2:0 [S0005 App/driver/bk4829.c#L1136-L1175]. SINGLE
- A data-TX filter test mode sets bits 2:0 = 100b (TX HPF off, pre-emphasis and LPF on) for AFSK and 111b for a flat response [S0083 manual/37-terminal-cps.md#L125], [S0083 manual/37-terminal-cps.md#L127]. SINGLE

See also (source conflicts): [C050](../../conflicts.md#c050) RAW / BYP receive on BK4829; [C062](../../conflicts.md#c062) Scrambler register recipe on RT-950 Pro (S0096).
