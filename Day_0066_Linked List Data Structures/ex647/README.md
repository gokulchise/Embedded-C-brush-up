# Exercise 647 — Singly linked list push and pop

## Question
Push preallocated nodes to the front and pop in LIFO order.

## Solution notes
O(1) per operation. Caller owns node storage; popped nodes are detached.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
8 pushes, 8 pops and empty pop verified.
```
