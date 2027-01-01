# Exercise 814 — Bounded piecewise linear interpolation

## Practical question
Convert a raw ADC value using a sorted calibration table; reject out-of-range inputs.

## Complexity
O(log N) lookup, O(1) space.

## Verification
Run the program with assertions enabled. See output.txt for the recorded host run. Inputs and extent assumptions are defined by the standalone test harness.
