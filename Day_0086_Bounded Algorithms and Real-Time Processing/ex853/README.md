# Exercise 853 — Wrap-safe earliest-deadline selection

## Question
Select earliest pending future deadline using unsigned distance from now; all admitted deadlines must lie within half a tick-counter range.

## Complexity and contract
O(n) time, O(1) storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
