# Exercise 670 — Transactional bulk FIFO insertion

## Practical question
Write a complete byte block only when space is sufficient. Reject without changing logical queue or data.

## Complexity
O(K) accepted block; O(1) rejection.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
648 bulk admission cases: PASS
```
