# Exercise 646 — Capstone: stable timestamp ordering

## Question
Sort up to eight sensor records by timestamp, preserving arrival order for equal timestamps. Reject excessive length before mutation.

## Solution notes
Bottom-up stable merge sort with bounded record scratch. O(n log n) time, O(n) scratch. Nonwrapping timestamps.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9841 stable record arrays verified.
```
