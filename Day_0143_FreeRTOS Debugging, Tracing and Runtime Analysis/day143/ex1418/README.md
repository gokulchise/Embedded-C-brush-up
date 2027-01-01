# Exercise 1418 — Bounded trace recorder

## Practical question
Retain newest four events in chronological order and count overwrites with saturation. Single serialized writer/reader.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
