# Exercise 1419 — Interrupt-to-task latency measurement

## Practical question
Measure unsigned elapsed cycles across wrap; maintain min, max, count and 64-bit sum. Reject samples above configured measurement horizon.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
