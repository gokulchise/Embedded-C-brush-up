# Exercise 860 — FIFO reference-model verification

## Question
Verify circular FIFO against a shifting-array oracle for every ten-operation history.

## Complexity and contract
O(1) ring operations; O(n) reference removal.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
