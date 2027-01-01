# Exercise 1424 — Bounded trace queue drain

## Practical question
Drain at most a configurable number of typed diagnostic events from a static FreeRTOS queue; zero budget leaves queue unchanged.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
