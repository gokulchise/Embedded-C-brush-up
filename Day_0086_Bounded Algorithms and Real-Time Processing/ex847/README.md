# Exercise 847 — Resumable bounded linear search

## Question
Inspect at most budget samples each call; preserve search state and stop on first match. Input remains unchanged during search.

## Complexity and contract
O(budget) per call, O(n) total, O(1) state.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
