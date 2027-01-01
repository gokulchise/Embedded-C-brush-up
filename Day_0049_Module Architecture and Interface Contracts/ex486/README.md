# Exercise 486 — Capstone: Instance-owned sensor service with injected backend

## Question
Implement a modular multi-instance service with owned config, injected read and clock callbacks, periodic acquisition, freshness checks and failure-preserved last sample. Test instance isolation and tick wrap. No physical hardware.

## Solution
See main.c and supporting modules. CHECK verifies normal and failure cases. Run the day-level verify.sh or compile all C files in this directory.
