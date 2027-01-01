# Exercise 880 — Rolling integer variance numerator

## Question
Maintain exact sum and sum of squares in a four-sample signed 16-bit rolling window; return n*sum2-sum*sum. Population variance equals result/n squared.

## Complexity and contract
O(1) per sample; 64-bit arithmetic.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
