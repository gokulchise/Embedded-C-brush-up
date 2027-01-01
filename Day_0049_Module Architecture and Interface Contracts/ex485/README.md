# Exercise 485 — Composed measurement service and atomic-at-API-boundary snapshot

## Question
Read two channels through injected callbacks. Publish the entire snapshot only if both succeed. Atomic at single-threaded API boundary, not a thread-safe operation.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
