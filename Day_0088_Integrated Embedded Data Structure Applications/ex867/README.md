# Exercise 867 — Sparse device registry

## Question
Maintain a dense list of active IDs from 0 to 7 with O(1) membership and removal by swapping the final entry.

## Complexity and contract
O(1) add, remove and membership; eight slots.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
