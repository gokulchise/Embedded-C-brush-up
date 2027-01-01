# Exercise 652 — Stable sorted linked-list insertion

## Question
Insert preallocated nodes in ascending order; new equal values follow existing equals.

## Solution notes
O(n) time; O(1) link storage. Node must not already belong to a list.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
729 stable insertion histories verified.
```
