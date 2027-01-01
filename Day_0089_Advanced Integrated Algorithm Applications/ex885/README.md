# Exercise 885 — Fault-aware shortest-hop routing

## Question
Find next hop from source to destination after excluding a failed device, using BFS; preserve output when unreachable.

## Complexity and contract
O(V squared) adjacency matrix, O(V) working storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
