# Exercise 680 — Linear probing and bounded lookup

## Practical question
Insert keys 7, 15 and 23 into eight slots; handle wraparound, missing keys and deletion.

## Complexity
O(CAP) worst-case; expected O(1) under suitable hashing and load.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
