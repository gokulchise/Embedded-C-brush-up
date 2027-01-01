# Exercise 1354: Injected watchdog refresh backend

## Practical question
Feed only when all required votes received and no fault; failed refresh latches inhibit; no physical watchdog register access.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
