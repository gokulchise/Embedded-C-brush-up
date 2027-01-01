# Exercise 874 — Dependency-aware foreground selection

## Question
Pick the lowest-index pending job whose prerequisite mask is satisfied. Distinguish no remaining jobs from blocked jobs.

## Complexity and contract
O(4) per selection; bitmask model, no hardware.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
