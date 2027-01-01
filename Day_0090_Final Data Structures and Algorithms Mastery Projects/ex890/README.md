# Exercise 890 — Wrap-safe event-rate window

## Question
Retain the latest eight timestamps and count events in an inclusive age window. Caller guarantees monotonic modular ticks and retained ages below half range; exact counts only when no qualifying events were evicted.

## Complexity and contract
O(1) insert, O(capacity) query.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
