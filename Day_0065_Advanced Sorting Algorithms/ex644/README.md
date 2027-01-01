# Exercise 644 — Quickselect order statistic

## Question
Find the kth smallest sample without fully sorting it. Reject invalid k.

## Solution notes
Worst O(n²), average O(n) for random order under suitable pivot assumptions; O(1) auxiliary space. Mutates input.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
52488 order statistics verified.
```
