# Exercise 650 — Delete first matching node

## Question
Unlink first matching node using pointer-to-pointer traversal. Preserve remaining order.

## Solution notes
O(n) search, O(1) unlink. Returns detached node; no free performed.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
8 deletion positions and empty deletion verified.
```
