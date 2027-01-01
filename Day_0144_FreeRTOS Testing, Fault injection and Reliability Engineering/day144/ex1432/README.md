# Exercise 1432 — Transactional startup failure matrix

## Practical question
Acquire four resources in order. On failure unwind only acquired resources in reverse order, continue rollback after cleanup error, report uncertainty. Failed acquisition assumed no side effect.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
