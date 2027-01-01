# Exercise 863 — Operation-count instrumentation

## Question
Count insertion-sort comparisons and shifts; verify exact worst-case counts on descending arrays.

## Complexity and contract
O(n squared) worst-case, O(1) storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
