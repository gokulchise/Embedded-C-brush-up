# Exercise 681 — Tombstones and duplicate-safe reuse

## Practical question
Delete an earlier colliding key, then update a later key; ensure no duplicate is inserted into the tombstone.

## Complexity
O(CAP) worst-case.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
