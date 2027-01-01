# Exercise 525 — Scatter-gather descriptor-chain validation

## Question
Validate a bounded descriptor index chain, reject cycles and invalid indices, and calculate total transfer size.

## Explanation
Validate each extent and total budget; a traversal exceeding descriptor count must be cyclic. This is an abstract chain, not an STM32F407 linked-list DMA feature.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
