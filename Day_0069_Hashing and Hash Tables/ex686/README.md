# Exercise 686 — Capstone: fixed-capacity sensor dictionary

## Practical question
Implement key/value insert, update, remove and lookup. Compare every operation in all length-6 histories over six event types against a direct-address oracle.

## Complexity
O(CAP) worst-case per operation; fixed storage.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
