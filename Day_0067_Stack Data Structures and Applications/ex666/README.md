# Exercise 666 — Capstone: Streaming nested command validator

## Practical question
Accept newline-delimited command text in arbitrary chunks. Validate nesting up to four levels. Invalid lines are discarded until newline; enforce a 16-character line limit.

## Complexity
O(N) total time; O(1) fixed state.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
49 split positions; 3 accepted, 4 rejected: PASS
```
