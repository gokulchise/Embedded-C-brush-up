# Exercise 862 — Guard-byte verification

## Question
Implement bounded copy, preserve guard bytes and destination on rejection.

## Complexity and contract
O(n) copy, O(1) space; nonoverlapping valid extents.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
