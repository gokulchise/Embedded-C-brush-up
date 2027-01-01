# Exercise 851 — Round-robin ready-mask arbitration

## Question
Find next ready channel starting at cursor; advance cursor after selection.

## Complexity and contract
O(C) worst case, O(1) storage; C=4.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
