# Exercise 855 — Incremental CRC-16 processing

## Question
Update CRC-16/CCITT-FALSE in chunks of at most budget bytes. Preserve state across calls.

## Complexity and contract
O(budget) byte work per call, 8 bit iterations per byte; O(1) state.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
