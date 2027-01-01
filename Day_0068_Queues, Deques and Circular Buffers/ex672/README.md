# Exercise 672 — Overwrite-oldest queue with loss count

## Practical question
Keep the latest four samples. Count overwritten entries with a saturating uint32 counter.

## Complexity
O(1) insert; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
1000 inserts; latest samples and saturated loss: PASS
```
