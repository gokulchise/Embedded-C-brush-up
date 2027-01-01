# Exercise 669 — Double-ended circular queue

## Practical question
Implement push and pop at either end with four slots. Compare all eight-operation sequences with a reference array.

## Complexity
O(1) per operation; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
65536 histories; 524288 deque transitions: PASS
```
