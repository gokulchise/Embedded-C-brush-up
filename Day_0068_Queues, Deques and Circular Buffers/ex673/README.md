# Exercise 673 — FIFO queue implemented with two stacks

## Practical question
Use an input stack and output stack. Move entries only when output is empty. Count transfers and verify FIFO order.

## Complexity
O(1) amortized, O(CAP) worst pop; O(CAP) total capacity, two arrays.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
1024 histories; FIFO and transfer bound: PASS
```
