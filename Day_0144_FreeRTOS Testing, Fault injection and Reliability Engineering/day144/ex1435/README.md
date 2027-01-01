# Exercise 1435 — FreeRTOS scripted fault worker and supervisor

## Practical question
Worker submits four scripted peripheral status results; supervisor checks sequence and exact expected error pattern. Finite waits and static resources. Real scheduler demonstration.

## Verification
Run `sh verify.sh` from package root. Mode: compile. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
