# Exercise 1422 — Diagnostic event rate limiter

## Practical question
Allow first event and then one per five ticks; count suppressed events with saturation. Track last emitted event, not last attempted event.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
