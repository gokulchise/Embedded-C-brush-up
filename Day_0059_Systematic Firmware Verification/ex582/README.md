# Exercise 582 — Metamorphic testing across input fragmentation

## Question
Prove that feeding an incremental byte checksum in different chunk boundaries produces the same final result as feeding a whole buffer.

## Explanation
A metamorphic relation describes how related inputs should affect output even when a separate expected value is inconvenient. For an additive modulo-256 checksum, partitioning a byte sequence must not change the result. Test every possible subset of the seven boundaries of an eight-byte sequence. Use a separate widened whole-buffer sum as the oracle. This pattern is useful for stream parsers, where UART and DMA chunk boundaries are not protocol boundaries.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
