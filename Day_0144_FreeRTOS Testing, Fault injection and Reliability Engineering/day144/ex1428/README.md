# Exercise 1428 — Transactional sample publication under I/O faults

## Practical question
Publish new value and revision only after successful, valid injected measurement. Preserve previous reading on all rejection paths.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
