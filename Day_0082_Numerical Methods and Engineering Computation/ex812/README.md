# Exercise 812 — Compensated floating-point summation

## Practical question
Use Kahan summation on a bounded measurement sequence to reduce rounding error. Test assumes IEEE 754 binary64 double and ordinary rounding; do not use fast-math.

## Complexity
O(N) time, O(1) space.

## Verification
Run the program with assertions enabled. See output.txt for the recorded host run. Inputs and extent assumptions are defined by the standalone test harness.
