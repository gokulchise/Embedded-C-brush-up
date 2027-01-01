# Exercise 894 — Consistent telemetry snapshot

## Question
Aggregate valid latest measurements for four devices, excluding missing/stale entries. Modular age assumes monotonic ticks and ages below half range. Return count, sum, min and max, preserve output if no fresh device.

## Complexity and contract
O(n) time, O(1) scratch; serialized state.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
