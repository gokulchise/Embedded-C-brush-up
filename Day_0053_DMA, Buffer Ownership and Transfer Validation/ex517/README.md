# Exercise 517 — DMA address and extent validation

## Question
Validate a simulated DMA address window [0x20000000,0x20001000). Reject zero length and out-of-window transfers.

## Explanation
Use subtraction after checking address bounds. The numerical window is an example, not an MCU DMA-accessibility guarantee.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
