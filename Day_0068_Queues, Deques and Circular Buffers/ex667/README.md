# Exercise 667 — Count-based circular FIFO

## Practical question
Use all four slots with head and count; test wrap, full and empty cases against a reference FIFO.

## Complexity
O(1) push/pop; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
1024 histories; 10240 FIFO checks: PASS
```
