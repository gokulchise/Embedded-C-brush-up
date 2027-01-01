# Exercise 1405 — FreeRTOS firmware staging owner task

## Practical question
Use static queues for fixed-size image chunks and status replies. The task owns a RAM staging image; verify sequential offsets, reject invalid chunks. Kernel-dependent demo.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: compile. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
