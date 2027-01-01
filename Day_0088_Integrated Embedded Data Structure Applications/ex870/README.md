# Exercise 870 — Timestamped circular sensor history

## Question
Store latest four records; count recent measurements with unsigned modular age. Caller advances time monotonically modulo 2^32 and retained ages remain below half range.

## Complexity and contract
O(1) append, O(4) query.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
