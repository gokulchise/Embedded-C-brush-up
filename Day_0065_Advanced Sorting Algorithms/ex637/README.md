# Exercise 637 — Top-down merge sort

## Question
Sort at most eight signed samples using recursive stable merge sort.

## Solution notes
O(n log n) time, O(n) scratch plus O(log n) call stack. Left wins ties.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9841 arrays matched qsort.
```
