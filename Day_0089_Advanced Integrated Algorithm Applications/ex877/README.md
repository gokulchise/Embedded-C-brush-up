# Exercise 877 — Weighted interval selection

## Question
Select nonoverlapping jobs for maximum total benefit; jobs are sorted by finish time, positive duration, at most six jobs with benefit <= 100.

## Complexity and contract
O(n squared) time, O(n) storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
