# Exercise 483 — Explicit driver lifecycle and recoverable shutdown

## Question
Model OFF, READY and UNKNOWN states. Shutdown failure marks UNKNOWN; further start is rejected until successful simulated recovery.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
