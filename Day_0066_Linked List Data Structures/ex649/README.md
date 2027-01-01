# Exercise 649 — First-match linked-list search

## Question
Find first node with matching sensor ID; return NULL for a missing ID.

## Solution notes
O(n) time, O(1) auxiliary. Requires an acyclic valid list.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
1024 searches verified.
```
