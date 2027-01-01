# Exercise 843 — Two-pointer capability intersection

## Question
Intersect two sorted unique ID arrays using a linear scan; caller supplies output capacity at least min(n,m), nonoverlapping.

## Complexity and contract
O(n+m) time, O(1) auxiliary storage excluding output.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
