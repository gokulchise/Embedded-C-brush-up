# Exercise 1398 — Canonical firmware manifest decoder

## Practical question
Decode a 9-byte manifest (version 1, big-endian image version and size); reject zero version, size or oversized image. Preserve output on failure.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
