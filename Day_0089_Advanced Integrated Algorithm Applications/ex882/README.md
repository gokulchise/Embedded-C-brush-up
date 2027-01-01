# Exercise 882 — Bounded LRU measurement cache

## Question
Implement a four-entry least-recently-used cache, updating recency on successful get and put; evict least recent key on full.

## Complexity and contract
O(capacity) operations, no allocation.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
