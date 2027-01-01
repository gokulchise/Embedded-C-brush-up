# Exercise 1444 — Bounded middleware service pump

## Practical question
Consume at most budget events from a static queue and pass them to callback in FIFO order. No reentrancy.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
