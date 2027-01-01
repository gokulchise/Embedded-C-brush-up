# Exercise 674 — Monotonic sequence-counter ring

## Practical question
Use uint32 counters and a power-of-two capacity. Modular subtraction gives occupancy while outstanding distance is bounded by capacity.

## Complexity
O(1) operations; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
16 starting positions near wrap; full/empty FIFO: PASS
```
