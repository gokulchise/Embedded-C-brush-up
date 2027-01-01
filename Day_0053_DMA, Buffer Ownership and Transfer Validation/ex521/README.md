# Exercise 521 — DMA buffer ownership and completion contracts

## Question
Model FREE, DEVICE and CPU ownership states. Publish received data only after successful completion.

## Explanation
Completion must represent actual transfer termination and visibility on the target. This is only an ownership state model.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
