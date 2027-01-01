# Exercise 879 — Verified majority vote

## Question
Find a strict majority in a bounded array using Boyer-Moore candidate selection followed by verification.

## Complexity and contract
O(n) time, O(1) space.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
