# Exercise 841 — Bounded run-length encoding

## Question
Encode bytes as count/value pairs; reject insufficient output capacity before writing. Source and destination must not overlap.

## Complexity and contract
O(n) time, O(1) extra storage; input <=255 bytes.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
