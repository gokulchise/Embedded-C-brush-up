# Exercise 1429 — Asymmetric fault qualification

## Practical question
Latch fault after three consecutive bad observations; require two good observations plus explicit reset. Bad observations invalidate recovery qualification.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
