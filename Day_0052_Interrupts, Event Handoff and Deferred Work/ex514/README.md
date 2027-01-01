# Exercise 514 — Timer capture intervals and counter rollover

## Question
Calculate elapsed ticks for a 16-bit free-running timer. Test capture 65530 followed by 4.

## Explanation
Unsigned modulo subtraction recovers the interval if fewer than 65536 ticks elapsed between captures.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
