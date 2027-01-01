# Exercise 1416 — Integrated tickless power-policy supervisor

## Practical question
Select RUN, SLEEP or STOP using kernel idle window, resource leases, pending work, clock readiness and energy break-even. Apply latency guard, cap sleep to 100 ticks; injected sleep backend reports actual elapsed ticks. Latch fault on impossible elapsed time. Policy model only; no actual tick suppression.

## Build and verification
Run `sh verify.sh` from package root. For real kernel build use the root README. Mode: run. Host tests use a sequential FreeRTOS API double; not hardware or kernel verification. Source: module.c, module.h, shared common/main.c. See output.txt for actual result.
