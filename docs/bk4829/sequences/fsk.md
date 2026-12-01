# BK4829 FSK modem sequences

Receive and transmit set-ups for the on-chip FSK modem with golden vectors. Register fields,
behaviour facts (byte order, scrambler, AC-coupled TX, 2400 baud) and open questions are in
[../features/fsk.md](../features/fsk.md). Tone 2 (REG_70<7:0>, REG_72) provides the bit-rate
generator; REG_72 = baud x 10.32444 (1200 -> 0x3065, 2400 -> 0x60CA truncated or 0x60CB rounded).

Common derivations:

- REG_5D = (length - 1): bits 15:8 = (n & 0xFF), bits 7:5 = (n >> 8) & 7. For 2040 bytes n = 2039 = 0x7F7, giving 0xF7E0; for Ferrite's 2036-byte frame (64 + 29 x 68) n = 2035 = 0x7F3, giving 0xF3E0; for 72 bytes n = 71 = 0x47, giving 0x4700. [S0486 p.33] [S0005 App/apps/pocsagrx/pocsagrx_app.c#L105-L108] [S0084 crates/ferrite-core/src/pagerrx.rs#L13]
- REG_59 control word = (scramble << 13) | (invert RX << 10) | ((preamble bytes - 1) << 4) | (4-byte sync << 3); with 16 preamble bytes and 4 sync bytes it is 0x00F8; clear RX FIFO adds bit 14 (0x40F8), RX enable adds bit 12 (0x10F8), clear TX FIFO bit 15 (0x80F8), TX enable bit 11 (0x08F8). [S0486 p.32] [S0084 drivers/bk4829/src/lib.rs#L600-L604]
- REG_3F interrupt mask for receive = sync (bit 1) | FIFO almost full (bit 12) | RX done (bit 13) = 0x3002; TX done is bit 15 (0x8000). [S0486 p.21-23] DS

## 1. POCSAG receive, K1 (field-measured)

```yaml golden
- name: fsk_rx_pocsag_1200_k1
  op: fsk_rx_arm
  args: {variant: k1_pocsagrx, baud: 1200, frame_bytes: 2040, sync: 0x7CD215D8}
  writes:
    - [0x3F, 0x0000]
    - [0x59, 0x0000]
    - [0x58, 0x0000]
    - [0x02, 0x0000]
    - [0x70, 0x00C3]
    - [0x72, 0x3065]
    - [0x5A, 0x7CD2]
    - [0x5B, 0x15D8]
    - [0x5C, 0x5625]
    - [0x5D, 0xF7E0]
    - [0x5E, 0x3204]
    - [0x58, 0x00C1]
    - [0x59, 0x40F8]
    - [0x59, 0x10F8]
    - [0x02, 0x0000]
    - [0x3F, 0x3002]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0005 App/apps/pocsagrx/pocsagrx_app.c#L105-L108", "S0005 App/apps/pocsagrx/pocsagrx_app.c#L406-L421", "S0005 App/apps/pocsagrx/README.md#L28-L38"]
```

Notes: the first four writes turn the modem off (ends any frame); turning the modem off and on is the way to end a frame, RX off/on alone is not.
Four FIFO words are read at each almost-full interrupt; the received word's low byte is the first byte off the air. The app measured this on a UV-K1 on a live 1200 baud channel. [S0005 App/apps/pocsagrx/README.md#L19-L48] SINGLE

## 2. POCSAG receive, Ferrite (RT-950 Pro), 1200 and 2400 baud

Ferrite writes the modem registers through its generic set-up (REG_58, REG_70, REG_72, sync, CRC, length, REG_59), then arms receive
(REG_59 with clear-RX-FIFO, then RX enable; interrupts read-modify-write). The REG_3F read value is mocked as 0x0000.

```yaml golden
- name: fsk_rx_pocsag_2400_ferrite
  op: fsk_rx_arm
  args: {variant: ferrite, baud: 2400, frame_bytes: 2036, sync: 0x7CD215D8, preamble: 16}
  writes:
    - [0x58, 0x00C9]
    - [0x70, 0x00AC]
    - [0x72, 0x60CA]
    - [0x5A, 0x7CD2]
    - [0x5B, 0x15D8]
    - [0x5C, 0x5625]
    - [0x5D, 0xF3E0]
    - [0x59, 0x00F8]
    - [0x59, 0x40F8]
    - [0x59, 0x10F8]
    - [0x3F, 0x3002]
  reads:
    - [0x3F, 0x0000]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 crates/ferrite-radio/src/chip.rs#L349-L366", "S0084 drivers/bk4829/src/lib.rs#L588-L618"]
- name: fsk_rx_pocsag_1200_ferrite
  op: fsk_rx_arm
  args: {variant: ferrite, baud: 1200, frame_bytes: 2036, sync: 0x7CD215D8, preamble: 16}
  writes:
    - [0x58, 0x00C1]
    - [0x70, 0x00AC]
    - [0x72, 0x3065]
    - [0x5A, 0x7CD2]
    - [0x5B, 0x15D8]
    - [0x5C, 0x5625]
    - [0x5D, 0xF3E0]
    - [0x59, 0x00F8]
    - [0x59, 0x40F8]
    - [0x59, 0x10F8]
    - [0x3F, 0x3002]
  reads:
    - [0x3F, 0x0000]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 crates/ferrite-radio/src/chip.rs#L349-L366", "S0084 drivers/bk4829/src/lib.rs#L588-L618"]
- name: fsk_rx_clear_ferrite
  op: fsk_rx_clear
  args: {variant: ferrite, baud: 1200}
  writes:
    - [0x59, 0x50F8]
    - [0x59, 0x10F8]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/lib.rs#L612-L618"]
- name: fsk_fifo_word_to_bytes
  op: fsk_read_word
  args: {}
  writes: []
  reads:
    - [0x5F, 0xD27C]
  result: [0x7C, 0xD2]
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/apps/pocsagrx/pocsagrx_app.c#L27-L30", "S0083 manual/27-decoders.md#L47", "S0438"]
```

Derivation: Ferrite's FSK2400 mode word 0x00C8 | enable = 0x00C9, 1200 baud 0x00C0 | 1 = 0x00C1 (receive gain 0); tone word = baud x 1,032,444 / 100,000 truncated (1200 -> 12389 = 0x3065, 2400 -> 24778 = 0x60CA);
REG_70 = (1 << 7) | 0x2C = 0x00AC; CRC word 0x5665 with bit 6 cleared = 0x5625; frame 2036 bytes as above. The FIFO word vector shows the byte order claim: low byte (0x7C) first on the air, then 0xD2 (first bytes of the POCSAG sync codeword 0x7CD215D8).
UV-21 (RT-950 family board, on-air tested) uses direct 2-FSK 2400 with REG_58 = 0x00E9 and REG_72 = 0x60CB and the RX audio high-pass off; its FIFO words are also byte-swapped. [S0438] SINGLE

## 3. FSK 1200 data (AirCopy style), K1 and K5

Setup (identical on K5 and K1 except REG_70): REG_70 = 0x00C3 (K1) / 0x00E0 (K5), REG_72 = 0x3065, REG_58 = 0x00C1, REG_5C = 0x5665 (CRC on),
REG_5D = frame length - 1 (0x4700 for 72 bytes), REG_5E = 0x3204. [S0005 App/driver/bk4829.c#L1108-L1116] [S0001 driver/bk4819.c#L497-L502] MULTI

Transmit: wait 30 ms, REG_3F = 0x8000, REG_59 = 0x8068, REG_59 = 0x0068, load the words, wait 20 ms, REG_59 = 0x2868 (with hardware scrambler; 0x0868 without), poll REG_0C bit 0 every 5 ms,
then REG_02 = 0, REG_3F = 0, REG_59 = 0x0068, REG_30 = 0. [S0005 App/driver/bk4829.c#L1687-L1726] [S0001 driver/bk4819.c#L840-L856] MULTI

```yaml golden
- name: fsk_setup_aircopy_1200_k1
  op: fsk_setup
  args: {variant: k1_aircopy}
  writes:
    - [0x70, 0x00C3]
    - [0x72, 0x3065]
    - [0x58, 0x00C1]
    - [0x5C, 0x5665]
    - [0x5D, 0x4700]
    - [0x5E, 0x3204]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L1108-L1116", "S0001 driver/bk4819.c#L497-L502"]
- name: fsk_send_aircopy_scrambled_k1
  op: fsk_send
  args: {variant: k1_aircopy, scramble: true, words: [0xF1A2, 0x7446], delay_ms: [30, 20]}
  writes:
    - [0x3F, 0x8000]
    - [0x59, 0x8068]
    - [0x59, 0x0068]
    - [0x5F, 0xF1A2]
    - [0x5F, 0x7446]
    - [0x59, 0x2868]
    - [0x02, 0x0000]
    - [0x3F, 0x0000]
    - [0x59, 0x0068]
    - [0x30, 0x0000]
  reads:
    - [0x0C, 0x0001]
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0005 App/driver/bk4829.c#L1687-L1726", "S0001 driver/bk4819.c#L840-L856"]
- name: fsk_send_aircopy_no_scramble
  op: fsk_send
  args: {variant: k1_aircopy, scramble: false, words: [0xF1A2, 0x7446], delay_ms: [30, 20]}
  writes:
    - [0x3F, 0x8000]
    - [0x59, 0x8068]
    - [0x59, 0x0068]
    - [0x5F, 0xF1A2]
    - [0x5F, 0x7446]
    - [0x59, 0x0868]
    - [0x02, 0x0000]
    - [0x3F, 0x0000]
    - [0x59, 0x0068]
    - [0x30, 0x0000]
  reads:
    - [0x0C, 0x0001]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0436", "S0005 App/driver/bk4829.c#L1687-L1726"]
- name: fsk_send_ferrite
  op: fsk_send
  args: {variant: ferrite, words: [0x1234], preamble: 16, sync4: true, scramble: false}
  writes:
    - [0x3F, 0x8000]
    - [0x59, 0x80F8]
    - [0x59, 0x00F8]
    - [0x5F, 0x1234]
    - [0x59, 0x08F8]
  reads:
    - [0x3F, 0x0000]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L194-L204"]
- name: fsk_tx_end_ferrite
  op: fsk_tx_end
  args: {variant: ferrite, preamble: 16, sync4: true, scramble: false}
  writes:
    - [0x02, 0x0000]
    - [0x3F, 0x0000]
    - [0x59, 0x00F8]
  reads:
    - [0x3F, 0x8000]
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0084 drivers/bk4829/src/tx.rs#L206-L212"]
```

Derivation: the first FIFO words are the K5/K1 roger table's first two entries (0xF1A2, 0x7446); REG_5D must already hold 2 x 2 - 1 = 3 bytes (0x0300) in a real transmission (the caller programs the length). Ferrite's TX REG_3F value is the read value with the FSK bits (0xF002) cleared and TX done (0x8000) set; at the end the FSK bits are cleared again (0x8000 & ~0xF002 = 0).
The transmitter must already be keyed in tone mode (REG_30 = 0xC3FA), mic ADC off. [S0084 drivers/bk4829/src/tx.rs#L10-L12] [S0436] SINGLE

## 4. FSK data tail ("digital roger") from stock K10 Pro

Stock K10 Pro sends a 7-word packet in FFSK mode at the end of a digital call: [S0095 v7/board/tx_signals.c#L18-L25] SINGLE
The same word table and register values appear in K5 code (REG_70 = 0x00E0, REG_5B = 0x55AA) and K1 code (REG_70 = 0x00C3, REG_5B = 0x5555). [S0001 driver/bk4819.c#L908-L933] [S0005 App/driver/bk4829.c#L1786-L1832] SINGLE

```yaml golden
- name: fsk_tx_digital_roger_k10pro
  op: fsk_tx_digital_roger
  args: {variant: k10pro, delay_ms: [20, 180]}
  writes:
    - [0x47, 0x6042]
    - [0x58, 0x37C3]
    - [0x72, 0x3065]
    - [0x70, 0x00C3]
    - [0x5D, 0x0D00]
    - [0x59, 0x8068]
    - [0x59, 0x0068]
    - [0x5A, 0x5555]
    - [0x5B, 0x55AA]
    - [0x5C, 0xAA30]
    - [0x5F, 0xF1A2]
    - [0x5F, 0x7446]
    - [0x5F, 0x61A4]
    - [0x5F, 0x6544]
    - [0x5F, 0x4E8A]
    - [0x5F, 0xE044]
    - [0x5F, 0xEA84]
    - [0x59, 0x0868]
    - [0x59, 0x0068]
    - [0x70, 0x0000]
    - [0x58, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0095 v7/board/tx_signals.c#L18-L25"]
```

## 5. NOAA SAME receive (Ferrite, unverified on air)

REG_58 = 0x03C4 | 1 (RX mode 000, bandwidth 010, gain 3, bits 7:6 set), tone 2 word = 520.833 baud x 10.32444, sync bytes "ZCZC" as 0x5A 0xC2 0x5A 0xC2 (SAME sends least significant bit first), CRC word 0xA730 with bit 6 cleared, 16 preamble bytes, up to 256 bytes. DTMF and SAME cannot share a chip (shared tone register and interrupt flags). [S0084 crates/ferrite-radio/src/chip.rs#L331-L346] [S0084 crates/ferrite-core/src/same_rx.rs#L21-L26] [S0083 manual/27-decoders.md#L41] SINGLE

See also (source conflicts): [C040](../../conflicts.md#c040) FFSK 1200/2400 (REG_58 mode 011) and 2400 baud FSK.
