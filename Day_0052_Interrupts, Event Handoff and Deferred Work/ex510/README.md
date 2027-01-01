# Exercise 510 — Write-one-to-clear acknowledgement and late arrivals

## Question
Model W1C status bits. Acknowledge observed flags without clearing a different flag that arrives later.

## Explanation
W1C writes use the observed mask, not a read-modify-write. A repeat of the same flag can coalesce before acknowledgement; this model does not guarantee occurrence counting.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
