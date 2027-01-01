# Exercise 654 — Floyd cycle detection

## Question
Detect cycles and return the entry node, including self-loops.

## Solution notes
O(n) time and O(1) auxiliary. All non-null links must be valid.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
44 cycle/acyclic cases verified.
```
