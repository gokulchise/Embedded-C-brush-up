# Exercise 1414 — Bounded work slice with resumable cursor

## Practical question
Process an array with a bounded per-call work budget; carry cursor and sum across invocations.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
