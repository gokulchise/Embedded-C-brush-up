# Exercise 684 — Transactional hash-table rebuild

## Practical question
Reinsert live slots into a clean scratch table and publish only after all insertions succeed.

## Complexity
O(CAP²) worst-case, O(CAP) scratch storage.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
