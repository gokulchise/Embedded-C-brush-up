# Exercise 838 — Early-exit threshold detection

## Question
Return first sample above a threshold and count probes; use n as not-found sentinel.

## Complexity and contract
O(n) worst case, O(1) best case; O(1) space.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
