# Exercise 839 — Packed boolean status table

## Question
Store 64 device flags in eight bytes; set, clear and read with bounds checking.

## Complexity and contract
O(1) per operation; eight bytes of flags.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
