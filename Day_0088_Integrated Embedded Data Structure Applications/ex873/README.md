# Exercise 873 — Stable merge of timestamped logs

## Question
Merge two ordered logs into caller storage; ties from log A precede log B. Reject insufficient capacity. No wrap ordering assumed.

## Complexity and contract
O(n+m) time, O(1) extra space; distinct buffers.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
