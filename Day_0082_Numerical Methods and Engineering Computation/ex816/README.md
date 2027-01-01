# Exercise 816 — Capstone: Linear sensor calibration

## Practical question
Fit voltage = gain*ADC + offset from 2..16 calibration pairs, reject degenerate or excessive residual fits and publish only on success.

## Complexity
O(N) fitting and residual check, O(1) auxiliary space.

## Verification
Run the program with assertions enabled. See output.txt for the recorded host run. Inputs and extent assumptions are defined by the standalone test harness.
