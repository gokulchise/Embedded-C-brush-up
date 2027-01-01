# Exercise 1339: Stack high-water diagnostic

## Practical question
Query actual remaining historical stack words for current task; convert to bytes and report. Requires real kernel and port.

## Verification
Compile-only against mock declarations. Expected behavior in source; real execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
