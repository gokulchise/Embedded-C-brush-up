# Exercise 1445 — FreeRTOS middleware service task

## Practical question
Dedicated worker owns simulated device, consumes typed requests and returns correlated response. Finite waits, static storage. Real scheduler required.

## Verification
Run `sh verify.sh` from package root. Mode: compile. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
