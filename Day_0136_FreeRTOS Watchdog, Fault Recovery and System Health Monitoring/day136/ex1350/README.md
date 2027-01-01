# Exercise 1350: Sticky fault latch and reset admission

## Practical question
Latch any active critical fault; clear only with explicit authorization and no active fault. Preserve history independently.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
