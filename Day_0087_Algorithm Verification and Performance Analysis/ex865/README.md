# Exercise 865 — Amortized buffer growth analysis

## Question
Model doubling an initially empty buffer, count copied entries and check a linear total-work bound.

## Complexity and contract
O(1) amortized append; model only, no allocation.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
