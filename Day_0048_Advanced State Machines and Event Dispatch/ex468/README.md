# Exercise 468 — Guarded transitions and unchanged state

## Question
Allow START only if idle, sensor ready, and interlock closed. Test all guard combinations; reject without state or counter change.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
