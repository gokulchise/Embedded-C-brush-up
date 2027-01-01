# Exercise 1348: Epoch-tagged health votes

## Practical question
Accept one healthy vote per task per epoch; reject duplicate or stale votes; reset votes only at explicit epoch advance. Retire at generation exhaustion.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
