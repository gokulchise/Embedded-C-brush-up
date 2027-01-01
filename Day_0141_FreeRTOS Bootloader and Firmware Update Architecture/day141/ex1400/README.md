# Exercise 1400 — Idempotent staging retransmission

## Practical question
Stage sequential blocks into a 16-byte RAM image; accept exact previously stored retransmissions, reject conflicting or partial overlaps.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
