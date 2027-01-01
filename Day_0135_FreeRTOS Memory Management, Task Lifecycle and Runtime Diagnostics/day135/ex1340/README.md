# Exercise 1340: Stack margin classification

## Practical question
Classify measured unused stack words: zero critical, 1–31 warning, >=32 normal; reject impossible measurement.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
