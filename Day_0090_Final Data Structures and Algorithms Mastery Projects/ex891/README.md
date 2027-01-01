# Exercise 891 — Transactional calibration table

## Question
Build sorted calibration points with strictly increasing raw coordinates and nondecreasing mV. Interpolate using integer arithmetic; reject outside range and preserve output. Bounds: raw <=4095, mV <=5000, capacity four.

## Complexity and contract
O(n squared) build, O(log n) lookup.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
