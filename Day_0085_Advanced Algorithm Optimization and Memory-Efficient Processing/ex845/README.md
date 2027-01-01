# Exercise 845 — Rolling bounded histogram

## Question
Maintain four-bin histogram over last eight categorical readings; reject invalid categories.

## Complexity and contract
O(1) per sample, O(window + bins) storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
