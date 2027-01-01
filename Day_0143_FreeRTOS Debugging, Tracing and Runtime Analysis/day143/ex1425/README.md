# Exercise 1425 — FreeRTOS queue-based task trace

## Practical question
Create a periodic worker that reports scheduled and observed tick counts to supervisor. Validate sequence and scheduled phase. No actual timing guarantee.

## Verification
Run `sh verify.sh` from package root. Mode: compile. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
