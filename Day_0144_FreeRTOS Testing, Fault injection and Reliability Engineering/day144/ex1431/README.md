# Exercise 1431 — Circuit breaker and probe admission

## Practical question
Open breaker after three failed attempts, wait five ticks, allow exactly one probe, close only on successful probe. Serialize callers; report completion exactly once.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
