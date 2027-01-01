# Exercise 850 — Saturating token-bucket admission

## Question
Refill a bounded token bucket at two tokens per tick, with wrap-safe elapsed time; accept only if sufficient tokens. Calls must be less than 2^32 ticks apart.

## Complexity and contract
O(1) time and storage per request.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
