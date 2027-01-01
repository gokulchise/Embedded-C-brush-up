# Exercise 640 — Quicksort with bounded recursion

## Question
Sort samples with three-way partitioning; recurse only into the smaller side.

## Solution notes
Worst O(n²), balanced O(n log n); O(log n) stack. Equal keys are excluded from recursion.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9841 arrays matched qsort.
```
