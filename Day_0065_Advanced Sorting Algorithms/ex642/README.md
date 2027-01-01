# Exercise 642 — Bounded counting sort

## Question
Sort readings in [-1,1] and reject out-of-domain input before changing it.

## Solution notes
O(n+k) time, O(k) counters for k possible keys; not a general comparison sort.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9841 arrays matched qsort.
```
