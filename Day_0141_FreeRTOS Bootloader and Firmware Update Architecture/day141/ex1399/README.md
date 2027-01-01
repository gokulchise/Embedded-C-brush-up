# Exercise 1399 — Firmware chunk admission

## Practical question
Accept sequential nonempty chunks no larger than 16 bytes within a declared image; update offset only on acceptance.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
