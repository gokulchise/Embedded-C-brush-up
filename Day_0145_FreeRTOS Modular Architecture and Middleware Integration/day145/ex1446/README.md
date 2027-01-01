# Exercise 1446 — Integrated middleware command service

## Practical question
One serialized service owns configuration and applies revision-checked commands from a static queue. Reserve response capacity before consuming request. Failed backend leaves config unchanged. Reject invalid revisions and values; never discard response due to backpressure.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
