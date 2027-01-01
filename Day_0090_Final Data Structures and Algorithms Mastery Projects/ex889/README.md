# Exercise 889 — Fragment-safe fixed-length stream parser

## Question
Collect frames with marker 0xA5 followed by ID, data and XOR checksum; use fixed length after marker, reject invalid checksums, reset after each candidate. This simple format cannot guarantee recovery from arbitrary byte loss.

## Complexity and contract
O(1) per byte, fixed parser state.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
