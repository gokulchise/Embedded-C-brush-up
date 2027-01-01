# Exercise 895 — Bounded acquisition-to-telemetry pipeline

## Question
Queue 12-bit samples; process at most a supplied budget; emit calibrated integer millivolts to bounded output FIFO, preserving input under output backpressure.

## Complexity and contract
O(budget) work, fixed two four-entry queues.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
