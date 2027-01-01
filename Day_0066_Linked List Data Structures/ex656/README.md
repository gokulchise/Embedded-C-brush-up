# Exercise 656 — Capstone: fixed-pool linked event queue

## Question
Implement a three-slot FIFO event queue with free-list allocation, explicit full rejection and no heap allocation. Verify every eight-event history of push 10, push 20, pop.

## Solution notes
O(1) push/pop, O(capacity) static storage; index links, no dynamic allocation. Verify active/free partition and FIFO oracle. Serialized calls only.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
6561 histories; 52488 FIFO and pool invariant checks passed.
```
