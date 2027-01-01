# Exercise 842 — In-place sorted deduplication

## Question
Compact a sorted array of device identifiers so each ID appears once.

## Complexity and contract
O(n) time, O(1) extra storage; sorted input required.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
