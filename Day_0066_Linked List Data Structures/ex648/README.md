# Exercise 648 — Head-tail FIFO linked list

## Question
Append and remove preallocated nodes using head and tail pointers.

## Solution notes
O(1) enqueue/dequeue. Clear tail when the last node leaves.

## Verification
Compile main.c with C11; assertions must remain enabled. The output below is from the host sanitizer run.

```text
1000 FIFO fill/drain cycles verified.
```
