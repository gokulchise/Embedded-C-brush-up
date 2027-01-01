# Exercise 857 — Binary search differential testing

## Question
Compare lower-bound search with a linear oracle on sorted arrays with duplicates.

## Complexity and contract
O(log n) lookup, O(1) space.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
