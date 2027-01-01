# Exercise 653 — Merge two sorted linked lists

## Question
Relink two disjoint sorted lists; preserve order and prefer left on ties.

## Solution notes
O(n+m) time, O(1) auxiliary. Consumes both input chains.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
25 merges verified.
```
