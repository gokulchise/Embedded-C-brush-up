# Exercise 1402 — Authenticated manifest admission policy

## Practical question
Require a trusted external verification result, compatible target, complete image, and strictly newer version than durable floor. No cryptography implemented.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
