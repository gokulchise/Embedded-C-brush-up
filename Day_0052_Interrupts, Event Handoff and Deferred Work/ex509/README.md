# Exercise 509 — Lost-event interleaving and atomic event exchange

## Question
Demonstrate how separate load and clear can lose a posted event; collect bits with atomic exchange instead.

## Explanation
The atomic read-modify-write linearizes collection. Repeated equal event bits are coalesced.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
