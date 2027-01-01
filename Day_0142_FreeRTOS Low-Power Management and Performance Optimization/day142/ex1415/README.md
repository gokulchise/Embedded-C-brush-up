# Exercise 1415 — FreeRTOS periodic profiling task

## Practical question
Use xTaskDelayUntil for periodic releases, collect actual wake lateness, notify supervisor after five samples. Kernel-dependent demonstration; no hard timing assertion.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: compile. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
