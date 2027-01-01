# Exercise 478 — Bounded instance registry with generation handles

## Question
Implement two instance slots. Each reservation gets a fresh generation; reject stale handles, full registry and generation exhaustion.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
