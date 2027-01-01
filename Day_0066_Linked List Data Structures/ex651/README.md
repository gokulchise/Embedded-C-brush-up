# Exercise 651 — Iterative linked-list reversal

## Question
Reverse an acyclic singly linked list without allocation or recursion.

## Solution notes
O(n) time and O(1) extra space; save next before changing the link.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
9 list lengths and double reversal verified.
```
