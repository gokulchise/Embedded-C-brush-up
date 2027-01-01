# Exercise 892 — Dependency and priority job dispatcher

## Question
Choose highest-priority unfinished job whose prerequisites are satisfied, tie by smallest ID. Return -1 if done and -2 if blocked. Four jobs, masks restricted to four bits.

## Complexity and contract
O(n) per dispatch, O(n) configuration.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
