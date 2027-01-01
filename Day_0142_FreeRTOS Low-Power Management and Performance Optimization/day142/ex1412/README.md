# Exercise 1412 — CPU busy and sleep residency accounting

## Practical question
Compute busy per-mille from independent busy/idle/sleep counters without double-counting; reject zero interval.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
