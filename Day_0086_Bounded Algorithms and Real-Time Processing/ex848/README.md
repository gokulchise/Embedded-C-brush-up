# Exercise 848 — Resumable insertion sorting

## Question
Perform at most one adjacent comparison and swap per step; maintain sort progress between calls.

## Complexity and contract
O(1) per step; O(n^2) total; O(1) state.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
