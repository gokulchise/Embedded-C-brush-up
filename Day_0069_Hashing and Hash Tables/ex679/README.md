# Exercise 679 — Separate chaining with a static pool

## Practical question
Store colliding keys in fixed-pool bucket chains; update existing keys and reject when full.

## Complexity
O(N) worst-case lookup/insertion; O(B+N) space.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
