# Exercise 1420 — Latency histogram and percentile bound

## Practical question
Count cycle samples in eight bins of ten cycles; final bin includes all values >=70. Compute nearest-rank percentile bin without floating point.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
