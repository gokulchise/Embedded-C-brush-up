# Exercise 682 — Double hashing with complete probe coverage

## Practical question
Use a power-of-two table and odd secondary step; enumerate all buckets for every key in 0–255.

## Complexity
O(CAP) worst-case probing, O(1) auxiliary space.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
