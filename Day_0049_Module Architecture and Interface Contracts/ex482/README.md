# Exercise 482 — Shared peripheral lease and stale release protection

## Question
Grant exclusive peripheral ownership to one nonzero client. Reject contention and stale lease release after reacquisition, including by same client.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
