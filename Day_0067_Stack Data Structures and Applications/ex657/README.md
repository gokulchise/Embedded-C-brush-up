# Exercise 657 — Bounded array stack

## Practical question
Implement push, pop and peek for four integers. Reject overflow and underflow; preserve output on failure.

## Complexity
O(1) per operation; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
4 3 2 1 
LIFO, overflow and underflow: PASS
```
