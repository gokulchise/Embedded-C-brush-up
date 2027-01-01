# Exercise 1410 — Low-power timer fractional conversion

## Practical question
Convert a 32768 Hz clock into 1000 Hz logical ticks, retaining fractional carry; verify segmented and combined conversion.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
