# Exercise 1407 — Peripheral sleep-mode voting

## Practical question
Combine active-resource restrictions into deepest permitted power mode (0 active, 1 sleep, 2 stop). Reject invalid votes.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
