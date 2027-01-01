# Exercise 840 — Checked signed delta encoding

## Question
Store first 16-bit sample and subsequent signed 8-bit differences; reject unrepresentable deltas transactionally.

## Complexity and contract
O(n) time; O(n) fixed scratch, at most 8 samples.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
