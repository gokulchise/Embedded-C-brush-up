# Exercise 852 — Weighted round-robin slots

## Question
Allocate service opportunities in a repeating schedule with channel weights 3:2:1; skip unready channels.

## Complexity and contract
O(S) per selection, O(1) state; S=6 schedule slots.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
