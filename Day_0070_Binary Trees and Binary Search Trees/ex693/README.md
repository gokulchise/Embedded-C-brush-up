# Exercise 693 — BST ordering validation with ancestor bounds

## Practical question
Reject trees that satisfy local parent comparisons but violate ancestor ordering; handle INT_MIN and INT_MAX.

## Complexity
O(N) time, O(H) stack.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
