# Exercise 645 — Merge two sorted sensor streams

## Question
Merge two ascending streams into a distinct output buffer with sufficient capacity.

## Solution notes
O(n+m) time, O(n+m) output storage, O(1) auxiliary; left stream wins ties.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
25 stream combinations and capacity rejection verified.
```
