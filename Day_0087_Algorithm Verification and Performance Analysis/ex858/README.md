# Exercise 858 — Sorting metamorphic properties

## Question
Verify insertion sort is idempotent and invariant under reversing input.

## Complexity and contract
O(n squared) time; O(1) working storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
