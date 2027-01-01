# Exercise 678 — Hash distribution and collision measurement

## Practical question
Compare a low-bit bucket index with a mixed integer hash for 16 aligned sensor IDs. Count occupancy and colliding insertions.

## Complexity
O(N+B) time, O(B) space.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
