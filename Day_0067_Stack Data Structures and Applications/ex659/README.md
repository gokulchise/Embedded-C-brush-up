# Exercise 659 — Constant-time minimum stack

## Practical question
Store the minimum at each stack depth, including duplicates; recover the previous minimum on pop.

## Complexity
O(1) per operation; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
6561 arrays; minimum restoration: PASS
```
