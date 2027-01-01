# Exercise 683 — Load factor admission policy

## Practical question
Admit at most six distinct keys in eight slots, but permit updates even at the limit.

## Complexity
O(CAP) worst-case; O(1) extra space.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
