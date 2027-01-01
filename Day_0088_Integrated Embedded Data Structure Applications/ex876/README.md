# Exercise 876 — Integrated diagnostic event manager

## Question
Track four active faults, count rising edges with saturation, coalesce pending reports and dispatch by severity, preserving active state. Compare all five-operation histories to a reference model.

## Complexity and contract
O(1) input update; O(4) selection; serialized model, not a safety shutdown path.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
