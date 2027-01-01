# Exercise 1409 — Sleep deadline and wake latency budgeting

## Practical question
Bound requested sleep by kernel idle window, external deadline, hardware counter limit and wake latency.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
