# Exercise 467 — Total transition tables with explicit rejection

## Question
Implement a total 3-state, 3-event table (idle/run/fault; start/stop/trip). Reject unsupported transitions, preserve state. Test all nine combinations.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
