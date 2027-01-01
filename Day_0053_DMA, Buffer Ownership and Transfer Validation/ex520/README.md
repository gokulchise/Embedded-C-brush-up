# Exercise 520 — DMA descriptor validation and direction

## Question
Validate RX/TX descriptors with a fixed peripheral endpoint, memory interval, width and item count.

## Explanation
Memory increment is required by this example. Peripheral address is fixed; item count is bounded before multiplication.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
