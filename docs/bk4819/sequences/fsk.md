# Sequences: FSK modem (packet TX/RX, MDC1200, APRS, roger burst)

Feature background: [../features/fsk.md](../features/fsk.md). The modem needs the radio already in TX (for sending) or RX (for receiving); the TX/RX power-path writes
(`REG_30`, `REG_37`) belong to the radio-mode sequences, except where a source writes them inside the FSK routine (shown here).

## Configure (plain FSK 1200, aircopy style)

Derivation: Tone2 on with gain 96 (REG_70 = 0x00E0), baud word 1200 Hz = 0x3065, REG_58 = 0x00C1 (FSK TX/RX mode 0, RX bandwidth 1.2K, preamble by sync MSB, bits 7:6 = 11, enable),
REG_5C = 0x5665 (CRC on), REG_5D = (bytes - 1) << 8 = 0x4700 for a 72-byte packet. The vendor reference writes the same words (with its own packet length).

```yaml golden
- name: fsk_configure_1200_72bytes
  op: fsk_configure
  args: {baud: 1200, bytes: 72, crc: true}
  writes:
    - [0x70, 0x00E0]
    - [0x72, 0x3065]
    - [0x58, 0x00C1]
    - [0x5C, 0x5665]
    - [0x5D, 0x4700]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L495-L503", "S0086 src/bk_fsk.c#L15-L28", "S0235 nicfw/bk4819/fsk.h#L7-L14"]
```

Derivation: idle / reset between packets (`ResetFSK`): interrupts off, REG_59 = 0x0068 (preamble field 6 = 7 bytes, sync 4 bytes, nothing enabled), 30 ms, radio idle (REG_30 = 0).

```yaml golden
- name: fsk_reset_idle
  op: fsk_reset
  args: {delay_ms: 30}
  writes:
    - [0x3F, 0x0000]
    - [0x59, 0x0068]
    - [0x30, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L505-L511", "S0086 src/bk_fsk.c#L36-L42"]
```

## Transmit a packet

Derivation (K5 stock `SendFSKData`): wait 20 ms; REG_3F = TX-finished (0x8000); pulse TX FIFO clear (REG_59 0x8068 then 0x0068); write the words to REG_5F (stock: 36 words, the
example uses 2); wait 20 ms; REG_59 = 0x2868 (TX enable bit 11 + scrambler bit 13); poll REG_0C bit 0 every 5 ms (up to 200 polls); REG_02 = 0; 20 ms; reset/idle as above.
For an unscrambled packet the start write is 0x0868.

```yaml golden
- name: fsk_tx_packet_2_words_scrambled
  op: fsk_tx_packet
  args: {words: [0xABCD, 0x1234], scramble: true}
  writes:
    - [0x3F, 0x8000]
    - [0x59, 0x8068]
    - [0x59, 0x0068]
    - [0x5F, 0xABCD]
    - [0x5F, 0x1234]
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
  sources: ["S0001 driver/bk4819.c#L834-L866", "S0086 src/bk_fsk.c#L47-L90", "S0235 nicfw/bk4819/fsk.c#L74-L87"]

- name: fsk_tx_packet_1_word_unscrambled
  op: fsk_tx_packet
  args: {words: [0x5555], scramble: false}
  writes:
    - [0x3F, 0x8000]
    - [0x59, 0x8068]
    - [0x59, 0x0068]
    - [0x5F, 0x5555]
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
  sources: ["S0436", "S0051 app/aprs_minimal.c#L215", "S0001 driver/bk4819.c#L834-L866"]
```

## Receive packets

Derivation (K5 stock `PrepareFSKReceive`): reset/idle; REG_02 = 0; REG_3F = 0; RX on (REG_37 = 0x1F0F; REG_30 = 0; REG_30 = 0xBFF1); REG_3F = RX-finished | FIFO-almost-full = 0x3000;
clear RX FIFO (REG_59 = 0x4068); enable RX with scrambler (REG_59 = 0x3068).

```yaml golden
- name: fsk_rx_start_scrambled
  op: fsk_rx_start
  args: {scramble: true}
  writes:
    - [0x3F, 0x0000]
    - [0x59, 0x0068]
    - [0x30, 0x0000]
    - [0x02, 0x0000]
    - [0x3F, 0x0000]
    - [0x37, 0x1F0F]
    - [0x30, 0x0000]
    - [0x30, 0xBFF1]
    - [0x3F, 0x3000]
    - [0x59, 0x4068]
    - [0x59, 0x3068]
  reads: []
  result: null
  order_matters: true
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L868-L888", "S0001 driver/bk4819.c#L346-L375", "S0086 src/bk_fsk.c#L93-L99", "S0235 nicfw/bk4819/fsk.h#L16-L31"]
```

Derivation: service the interrupt: REG_0C bit 0 set -> write REG_02 = 0, read REG_02; bit 12 (almost full) -> read four words from REG_5F (the reset REG_5E[2:0] threshold is 4);
loop until REG_0C bit 0 is clear.

```yaml golden
- name: fsk_rx_service_almost_full
  op: fsk_rx_service
  args: {words_per_interrupt: 4}
  writes:
    - [0x02, 0x0000]
  reads:
    - [0x0C, 0x0001]
    - [0x02, 0x1000]
    - [0x5F, 0x1111]
    - [0x5F, 0x2222]
    - [0x5F, 0x3333]
    - [0x5F, 0x4444]
    - [0x0C, 0x0000]
  result: {words: [0x1111, 0x2222, 0x3333, 0x4444]}
  order_matters: true
  confidence: MULTI
  sources: ["S0001 app/app.c#L503-L580", "S0235 nicfw/bk4819/fsk.c#L2-L24", "S0086 src/bk_fsk.c#L105-L130"]
```

## Roger "MDC" FFSK burst (K5 stock `PlayRogerMDC`)

Derivation: AF route mute; REG_58 = 0x37C3 (TX FFSK 1200/1800, RX mode 5, gain 3, RX BW 1); baud word 0x3065; Tone2 on 0x00E0; REG_5D = 0x0D00 (14 bytes = 7 words); clear TX FIFO (0x8068/0x0068);
sync bytes 55 55 55 AA; CRC off (REG_5C 0xAA30); seven words from the roger table; wait 20 ms; TX enable (REG_59 0x0868, no scrambler); wait 180 ms; stop; Tone2 off; modem off.

```yaml golden
- name: fsk_roger_mdc_burst_k5
  op: fsk_roger_burst
  args: {wait_ms: 180}
  writes:
    - [0x47, 0x6040]
    - [0x58, 0x37C3]
    - [0x72, 0x3065]
    - [0x70, 0x00E0]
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
  confidence: MULTI
  sources: ["S0001 driver/bk4819.c#L24-L27", "S0001 driver/bk4819.c#L909-L934", "S0004 driver/bk4819.c#L1721-L1768", "S0539 driver/bk4819.c#L1673-L1708"]
```

## MDC1200 receive setup (S0128)

Derivation: register table written by the Chinese-fork `enable_msg_rx`: Tone2 on, baud 1200, REG_58 = 0x3F03 (FFSK 1200/1800 TX and RX, gain 3), sync bytes = bit-XORed MDC1200 sync (0x7240, 0x99A7), CRC off, FIFO threshold 0x0201,
length 0x3600, clear then enable RX (0xC008 then 0x1008), clear interrupts. (S0002 uses the same sync and REG_5C but length 0x0D00.)

```yaml golden
- name: mdc1200_rx_setup_s0128
  op: mdc1200_rx_setup
  args: {}
  writes:
    - [0x70, 0x00E0]
    - [0x72, 0x3065]
    - [0x58, 0x3F03]
    - [0x5A, 0x7240]
    - [0x5B, 0x99A7]
    - [0x5C, 0x5625]
    - [0x5E, 0x0201]
    - [0x5D, 0x3600]
    - [0x59, 0xC008]
    - [0x59, 0x1008]
    - [0x02, 0x0000]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0128 driver/bk4819.c#L2276-L2287", "S0002 driver/bk4819.c#L2014-L2221"]
```

## APRS AFSK 1200 receive setup (S0154)

Derivation: REG_58 = 0x33C3 (TX mode 1, RX mode 4, gain 3, RX BW 1), baud 1200, sync words 0xFEFE 0xFEFE (NRZI image of the flag run), CRC off (0xAA30), length 0xFF00, clear RX FIFO
(0x4068) then enable RX unscrambled (0x1068), interrupts: sync | almost full | RX finished = 0x3002.

```yaml golden
- name: aprs_rx_setup_s0154
  op: aprs_rx_setup
  args: {}
  writes:
    - [0x3F, 0x0000]
    - [0x58, 0x33C3]
    - [0x72, 0x3065]
    - [0x5A, 0xFEFE]
    - [0x5B, 0xFEFE]
    - [0x5C, 0xAA30]
    - [0x5D, 0xFF00]
    - [0x59, 0x4068]
    - [0x59, 0x1068]
    - [0x3F, 0x3002]
  reads: []
  result: null
  order_matters: true
  confidence: SINGLE
  sources: ["S0154 src/aprs.c#L33-L52"]
```

See also (source conflicts): [C017](../../conflicts.md#c017) REG_0B[4] FSK CRC indicator polarity; [C029](../../conflicts.md#c029) FSK RX mode code for FFSK 1.2k/1.8k and APRS; [C030](../../conflicts.md#c030) REG_5D length convention (N or N-1); [C040](../../conflicts.md#c040) FFSK 1200/2400 (REG_58 mode 011) and 2400 baud FSK.
