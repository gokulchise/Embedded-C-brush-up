# Exercise 663 — Monotonic stack for next greater value

## Practical question
Find the first strictly greater sample to the right of every input element. Use n as absent sentinel.

## Complexity
O(N) time; O(N) stack and output.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
6561 arrays; next-greater oracle: PASS
```
