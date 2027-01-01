# Exercise 896 — Integrated bounded industrial sensor service

## Question
Maintain three latest sensor values, reject invalid IDs or ADC counts, apply hysteretic alarms (>=3000, <=2500), count rising edges saturating at 255, coalesce pending reports and dispatch highest priority first. Each report includes ID, count, active state and latest sample. Exhaustively compare short operation histories with independent per-sensor reference state.

## Complexity and contract
O(1) update, O(3) dispatch, fixed storage; serialized educational model, not safety protection.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
