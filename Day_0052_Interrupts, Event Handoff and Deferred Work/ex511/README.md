# Exercise 511 — Occurrence counters and explicit saturation accounting

## Question
Count occurrences up to 255 and count discarded increments up to UINT32_MAX.

## Explanation
A saturating counter does not wrap. Lost-event accounting is also saturating. Single-context simulation.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
