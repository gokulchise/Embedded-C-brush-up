# Exercise 866 — Verified bounded sensor lookup service

## Question
Build a sorted index of unique IDs transactionally, reject duplicates, and compare lookup with linear reference across all input permutations of four keys.

## Complexity and contract
O(n squared) build, O(log n) lookup, O(n) storage; capacity 4.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
