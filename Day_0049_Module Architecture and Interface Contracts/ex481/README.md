# Exercise 481 — Injected clock interface and deterministic service tests

## Question
Inject a clock callback into a freshness service. Test 99 ms and 100 ms at tick rollover without sleeping.

## Solution
See main.c. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
