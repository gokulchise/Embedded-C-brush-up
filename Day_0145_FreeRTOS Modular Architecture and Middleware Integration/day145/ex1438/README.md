# Exercise 1438 — Dependency-aware service registry

## Practical question
Start registered services only after all dependencies have started; reject duplicate starts and invalid dependency IDs. Four services.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
