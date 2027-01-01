# Exercise 1411 — Cycle counter execution profiling

## Practical question
Measure wrap-safe cycle durations; track maximum, cumulative duration and deadline budget violations. Saturate counters.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
