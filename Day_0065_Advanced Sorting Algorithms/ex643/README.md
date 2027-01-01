# Exercise 643 — LSD radix sort for uint32_t

## Question
Sort eight unsigned readings with four stable byte passes.

## Solution notes
O(4(n+256)) time, O(n+256) scratch. Explicit unsigned shifts avoid signed ordering ambiguity.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
2000 radix arrays matched qsort.
```
