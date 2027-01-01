# Exercise 677 — Direct-address lookup

## Practical question
Store integer sensor values for IDs 0–15; reject out-of-range or absent IDs without modifying the output.

## Complexity
O(1) time, O(U) space for key universe U.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
