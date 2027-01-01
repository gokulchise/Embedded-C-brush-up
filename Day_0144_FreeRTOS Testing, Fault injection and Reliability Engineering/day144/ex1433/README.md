# Exercise 1433 — Queue saturation fault and recovery

## Practical question
Use static FreeRTOS queue; latch data-loss state if admission fails, reject subsequent sends, drain and explicitly reconcile only after producer is quiescent.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
