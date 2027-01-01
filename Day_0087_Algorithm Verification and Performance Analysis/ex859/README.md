# Exercise 859 — Permutation preservation oracle

## Question
Validate a candidate sorted byte array by comparing frequency counts; reject corrupt output.

## Complexity and contract
O(n+256) time, O(256) storage; n <= 256.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
