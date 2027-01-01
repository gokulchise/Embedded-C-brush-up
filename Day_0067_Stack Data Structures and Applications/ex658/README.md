# Exercise 658 — Two stacks sharing one array

## Practical question
Grow two stacks from opposite ends of six slots. Reject collision; test every split of capacity.

## Complexity
O(1) push/pop; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
7 capacity splits; collision and LIFO: PASS
```
