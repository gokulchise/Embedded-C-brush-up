# Exercise 869 — Recent packet duplicate suppression

## Question
Reject packet IDs already present in the last four accepted IDs; rejected duplicates do not refresh history.

## Complexity and contract
O(4) lookup, fixed four-entry history.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
