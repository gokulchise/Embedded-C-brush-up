# Exercise 1408 — Reference-counted peripheral power lease

## Practical question
Enable on first lease, disable on final release. Preserve reference count and latch uncertainty on backend failure. Serialized owner.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
