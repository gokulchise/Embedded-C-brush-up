# Exercise 887 — Transactional configuration dictionary

## Question
Maintain a bounded sorted key/value dictionary. Apply a batch of at most four writes to a scratch copy and reject a new key if capacity is exceeded.

## Complexity and contract
O(k*n) time; O(n) scratch; capacity four.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
