# Exercise 1436 — Integrated actuator fault injection and recovery supervisor

## Practical question
Model serialized actuator service with OFF, ACTIVE and FAULT modes and known/unknown output. Failed writes mark state unknown, prohibit activation until explicit recovery with healthy interlock and confirmed OFF write. Trip forces fault even if output write succeeds. Repeated fault count saturates, no automatic restart. Hardware backend must accurately report confirmation.

## Verification
Run `sh verify.sh` from package root. Mode: run. See output.txt. The shared main and mock are host test support; no physical hardware or real kernel verification.
