# Exercise 856 — Capstone: budgeted fair telemetry processor

## Question
Service three fixed-capacity sensor queues round-robin under a global per-call sample budget. Reject full queue; preserve FIFO per channel; accumulate processed samples.

## Complexity and contract
O(C * budget) per call, bounded C=3; O(C * capacity) storage. Counters and sums use uint64_t modulo arithmetic.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
