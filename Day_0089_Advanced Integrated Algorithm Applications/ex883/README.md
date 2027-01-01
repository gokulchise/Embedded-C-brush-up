# Exercise 883 — Transactional sorted-table batch update

## Question
Apply a batch of updates to a sorted table of four unique device IDs; reject entire batch if any ID is missing.

## Complexity and contract
O(k log n) time, O(n) scratch.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
