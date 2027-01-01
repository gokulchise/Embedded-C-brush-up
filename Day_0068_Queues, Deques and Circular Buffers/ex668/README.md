# Exercise 668 — Reserved-slot circular buffer

## Practical question
Distinguish full and empty using head and tail only. Eight physical slots provide seven usable entries.

## Complexity
O(1) push/pop; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
32 fill/drain cycles; usable capacity=7: PASS
```
