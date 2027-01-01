# Exercise 641 — In-place heapsort

## Question
Build a max heap and extract the largest element until sorted.

## Solution notes
O(n log n) worst-case time, O(1) extra space, unstable.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9841 arrays matched qsort.
```
