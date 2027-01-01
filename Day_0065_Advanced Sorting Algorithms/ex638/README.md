# Exercise 638 — Bottom-up merge sort

## Question
Sort at most eight samples by merging runs of width 1, 2, 4.

## Solution notes
O(n log n) time and O(n) scratch, no recursion.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9841 arrays matched qsort.
```
