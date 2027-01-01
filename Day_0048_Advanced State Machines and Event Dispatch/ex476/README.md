# Exercise 476 — Capstone: Nonblocking guarded actuator supervisor

## Question
Implement START, STOP, TRIP and RESET with coalesced priority, live interlock, a latched fault, explicit restart, and wrap-safe startup delay. Host simulation only.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
