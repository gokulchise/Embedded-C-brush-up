# Exercise 1413 — Coalesced telemetry publication

## Practical question
Suppress unchanged telemetry, preserve dirty state after failed backend publication, invalidate confirmed cache on link reset.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
