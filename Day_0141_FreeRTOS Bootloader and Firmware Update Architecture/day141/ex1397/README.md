# Exercise 1397 — Firmware partition extent validation

## Practical question
Check nonempty aligned image extents within a reserved slot; avoid overflow and reject out-of-range offsets.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
