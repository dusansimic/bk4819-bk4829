---
reg: 0x4E
chip: bk4829
name: Squelch delays and open glitch threshold
access: RW
reset: 0x6F08
documented_by_vendor: true
---

# REG_4E: Squelch delays and open glitch threshold

Bits 15:12 = squelch-1 (open) delay setting, bits 11:8 = squelch-0 (close) delay setting, bits 7:0 = glitch threshold for squelch = 1 [S0486 p.27]. Reset 0x6F08 [S0486 p.39]. The delay unit is not stated by the vendor; a bench driver found that raising the open delay to 7 prevented scans from stopping on carriers, while 0 worked [S0083 manual/12-squelch.md#L116].

BK4819 equivalent: differs (see below) ([REG_4E](../../bk4819/registers/REG_4E.md)). BK4819 places the delays in bits 13:11 (open, 5 ms steps) and 10:9 (close) [S0466 p.18]; the BK4829 table uses bits 15:12 and 11:8. Writing the BK4819 layout clears the BK4829 close delay [S0083 manual/12-squelch.md#L69].

Reset value (whole word): 0x6F08 [S0486 p.39] DS

## Fields

| Bits | Name | Access | Reset | Description | Conf. | Sources |
|---|---|---|---|---|---|---|
| 15:12 | SQL_OPEN_DELAY | RW | 0b0110 | Squelch=1 Delay Setting. | DS | [S0486 p.27] |
| 11:8 | SQL_CLOSE_DELAY | RW | 0b1111 | Squelch=0 Delay Setting. | DS | [S0486 p.27] |
| 7:0 | GLITCH_THR_OPEN | RW | 0x08 | Glitch threshold for Squelch =1 | DS | [S0486 p.27] |

## Values used in practice

| Value | Context | Conf. | Sources |
|---|---|---|---|
| 0x6F00 + open_glitch_threshold | K1 stock (a6 + 0x6F00): open delay 6, close delay 0xF, glitch threshold in bits 7:0 | MULTI | [S0046 openocd/fw_annotated.c#L19503], [S0095 v7/board/bk4829.c#L808], [S0005 App/driver/bk4829.c#L807-L812] |
| 0x3815 | RT-950 Pro stock start-up: open delay 3, close delay 8, glitch threshold 0x15 | SINGLE | [S0096 src/drivers/bk4829.c#L222], [S0084 drivers/bk4829/src/lib.rs#L127] |
| 0x6F00 + 0x30 | RT-950 Pro driver (S0096) squelch path: open delay 6, close 0xF, glitch 0x30 | SINGLE | [S0096 src/drivers/bk4829.c#L737] |

## Notes

- K1 armel writes the value as (1 << 14) | (5 << 11) | (3 << 9) | (1 << 8) | glitch = 0x6F00 + glitch: in BK4819 terms open delay 5 and close delay 3, in BK4829 terms 6 and 0xF [S0005 App/driver/bk4829.c#L807-L812]. The value coincides with the BK4829 reset 0x6F08 apart from the glitch byte. INFER
- Stock RT-950 Pro firmware writes 0x3815 once at start-up and never changes it [S0083 manual/12-squelch.md#L116]. Read with the BK4829 layout this is open delay 3, close delay 8, glitch 0x15; read with the BK4819 layout (bits 13:11) the same word looks like an open delay of 7, which is how an earlier firmware revision interpreted it [S0083 manual/12-squelch.md#L68-L69]. DS (layout) / SINGLE (value)
- Scan steps write a delay of 0 into bits 15:12 keeping bits 11:8 [S0084 drivers/bk4829/src/lib.rs#L444-L450]. SINGLE

See also (source conflicts): [C026](../../conflicts.md#c026) REG_4E squelch delay field layout (and the vendor "0b111" default).
