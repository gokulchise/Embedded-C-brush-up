# Exercise 1434 — Diagnostic fault record bit corruption test

## Practical question
Serialize fault code and sequence in canonical five-byte record with CRC-8 polynomial 0x07. Verify every single-bit mutation is rejected; CRC is not authentication.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
