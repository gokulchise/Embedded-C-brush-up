# Exercise 507 — Interrupt enable, pending and delivery eligibility

## Question
Model pending and enabled bitmasks plus global masking. Pending events must survive masking.

## Explanation
Delivery eligibility is pending & enabled when globally unmasked. Explicit acknowledgement clears only the selected pending bits.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
