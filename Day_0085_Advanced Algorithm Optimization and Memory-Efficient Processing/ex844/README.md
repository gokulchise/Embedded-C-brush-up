# Exercise 844 — Streaming two-largest measurements

## Question
Track largest and second largest observations (duplicates count) without storing samples.

## Complexity and contract
O(1) per sample, O(1) storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
