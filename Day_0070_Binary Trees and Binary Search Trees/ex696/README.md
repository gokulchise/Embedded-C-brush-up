# Exercise 696 — Capstone: balanced calibration threshold lookup

## Practical question
Build a balanced static BST from eight sorted unique voltage thresholds. For every query 0–5000 mV, return the greatest threshold not exceeding the input and compare with a linear oracle. Preserve output if none qualifies.

## Complexity
O(N) build, O(log N) lookup for the balanced tree; O(N) node storage.

## Verification
Build with C11; keep assertions enabled. Run the program and compare with output.txt. This is a serialized host model, not hardware timing verification.
