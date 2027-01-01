# Exercise 849 — Budgeted ring-buffer draining

## Question
Consume at most budget queued samples in a foreground call; preserve FIFO order.

## Complexity and contract
O(min(count,budget)) time; O(1) state excluding queue.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
