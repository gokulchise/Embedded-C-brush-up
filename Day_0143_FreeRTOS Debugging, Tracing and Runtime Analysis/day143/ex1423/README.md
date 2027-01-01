# Exercise 1423 — Trace sequence gap detection

## Practical question
Track monotonically increasing uint32_t sequence modulo 2^32; reject duplicates and old/ambiguous half-range records. Count gaps saturating.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
