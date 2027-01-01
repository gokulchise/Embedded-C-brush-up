# Exercise 655 — Doubly linked list unlink

## Question
Remove a known member of a doubly linked list in constant time.

## Solution notes
O(1) unlink given a valid member. Membership is a caller precondition.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
8 unlink positions and complete drain verified.
```
