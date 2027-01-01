# Exercise 871 — Priority alarm selection

## Question
Select highest severity active alarm, breaking ties by smallest ID. Return 8 when no alarm is active.

## Complexity and contract
O(8) time, O(1) space.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
