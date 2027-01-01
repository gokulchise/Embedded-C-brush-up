# Exercise 1404 — Durable trial-attempt reservation

## Practical question
Debit a trial boot attempt via injected durable commit before allowing trial execution; latch uncertainty after failed commit and require reload.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
