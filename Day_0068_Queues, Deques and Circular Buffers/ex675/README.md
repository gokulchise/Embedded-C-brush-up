# Exercise 675 — Fair service of multiple bounded FIFOs

## Practical question
Select one nonempty channel per call, rotating the starting index. Check all ready masks and repeated service under sustained load.

## Complexity
O(number of channels) worst scan; O(1) state.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
64 ready-mask/start cases; 40 fair selections: PASS
```
