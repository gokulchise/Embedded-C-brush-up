# Exercise 516 — Capstone: Interrupt-to-foreground UART receive pipeline

## Question
Implement an 8-slot SPSC RX ring with ISR budget 3, FIFO order, overflow accounting and foreground budget 2.

## Explanation
Producer owns head; consumer owns tail. Acquire/release publishes bytes and returns slots. Atomic operations require target-specific ISR suitability checks. ISR accepts simulated hardware bytes, counts rejected bytes; no real UART.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
