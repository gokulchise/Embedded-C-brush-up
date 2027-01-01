# Exercise 660 — Balanced delimiter validation

## Practical question
Validate (), [] and {} in a bounded expression. Ignore ordinary characters. Reject mismatches and nesting beyond eight.

## Complexity
O(N) time; O(depth limit) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
8 delimiter cases; mismatch and depth limit: PASS
```
