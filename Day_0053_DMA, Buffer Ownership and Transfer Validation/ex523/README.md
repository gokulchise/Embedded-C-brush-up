# Exercise 523 — Cancellation and quiescence before reuse

## Question
Model cancellation request and separate hardware-quiescence confirmation. Reject reuse before quiescence.

## Explanation
Cancellation is not completion. Real hardware must confirm stopped accesses, clear pending events and satisfy memory ordering before reuse.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
