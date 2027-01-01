# Exercise 878 — Sweep-line peak occupancy

## Question
Calculate peak simultaneous half-open resource intervals, processing ends before starts at equal ticks; at most four intervals.

## Complexity and contract
O(n squared) insertion sort, O(n) event storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
