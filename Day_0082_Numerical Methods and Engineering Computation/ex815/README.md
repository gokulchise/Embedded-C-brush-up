# Exercise 815 — First-order numerical low-pass filter

## Practical question
Apply y[k]=y[k-1]+alpha*(x[k]-y[k-1]) with finite bounded inputs.

## Complexity
O(1) per sample, O(1) space.

## Verification
Run the program with assertions enabled. See output.txt for the recorded host run. Inputs and extent assumptions are defined by the standalone test harness.
