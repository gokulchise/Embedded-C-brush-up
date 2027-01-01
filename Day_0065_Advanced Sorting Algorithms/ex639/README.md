# Exercise 639 — Three-way partition

## Question
Partition signed samples into less-than, equal-to and greater-than pivot regions.

## Solution notes
O(n) time, O(1) auxiliary space; no stability guarantee.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
6561 partitions verified.
```
