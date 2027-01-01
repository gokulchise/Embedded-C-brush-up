# Exercise 512 — Bounded interrupt service and deferred FIFO draining

## Question
Move at most two bytes per simulated ISR into a four-byte FIFO. Defer processing to foreground.

## Explanation
Budget bounds work per call, not elapsed execution time; stop when software storage is full.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
