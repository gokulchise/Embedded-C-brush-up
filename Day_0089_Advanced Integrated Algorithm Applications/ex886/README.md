# Exercise 886 — Weighted diagnostic window planner

## Question
Return a maximum-benefit set of four nonoverlapping diagnostic intervals, with deterministic ties favoring exclusion of the later job. Sorted by end time; reject malformed inputs transactionally.

## Complexity and contract
O(n squared) time, O(n) DP and reconstruction storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
