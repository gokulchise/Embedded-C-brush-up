# Exercise 1443 — Middleware request cancellation and reply correlation

## Practical question
Model one in-flight operation. Cancel invalidates current token; never reuse generation. Completion only accepted for active matching token. Cancellation is logical, not hardware abort.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
