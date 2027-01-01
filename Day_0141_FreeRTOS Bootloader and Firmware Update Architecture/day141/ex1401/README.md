# Exercise 1401 — Incremental firmware CRC-32

## Practical question
Implement reflected CRC-32/ISO-HDLC, compare standard known vector and all split positions. CRC is not authentication.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
