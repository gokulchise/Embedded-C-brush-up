# Exercise 884 — Maximum peripheral matching

## Question
Find maximum number of jobs assigned to distinct compatible channels via augmenting paths. Four jobs and four channels.

## Complexity and contract
O(VE) standard augmenting path method; bounded recursion.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
