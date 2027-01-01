# Exercise 872 — Coalesced event counters

## Question
Record event classes using a saturating occurrence count and pending bit. Drain one class at a time in ascending ID order.

## Complexity and contract
O(1) record, O(4) drain; serialized access.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
