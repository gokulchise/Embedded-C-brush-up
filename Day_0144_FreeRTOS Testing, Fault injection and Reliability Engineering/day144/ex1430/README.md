# Exercise 1430 — Retry classification and bounded attempts

## Practical question
Retry only known-no-effect transient failure, up to three total attempts. Stop on permanent or uncertain outcome; never blindly retry uncertain side effects.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
