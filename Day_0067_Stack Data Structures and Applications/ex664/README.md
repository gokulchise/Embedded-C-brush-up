# Exercise 664 — Iterative depth-first reachability

## Practical question
Use a stack instead of recursion to traverse a six-vertex graph. Mark vertices when pushed to prevent duplicates.

## Complexity
O(V^2) with adjacency matrix; O(V) stack.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
6 roots; cycles and isolated vertex: PASS
```
