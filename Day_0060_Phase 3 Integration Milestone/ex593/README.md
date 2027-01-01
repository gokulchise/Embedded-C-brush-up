# Exercise 593 — Configuration update and interrupted-commit recovery

## Question
Model two independent configuration slots. Preserve the last committed record while preparing its successor. Recover the newest valid record after interruption before or after the commit step.

## Explanation
A configuration transaction first validates semantic constraints, then prepares a candidate in an inactive slot. A commit indicator makes that candidate eligible only after its body has been prepared and checked. Boot recovery chooses the highest valid generation in this nonwrapping model. Generation exhaustion is explicitly rejected. The simulation models logical write steps; real flash must separately guarantee erase isolation, program order, integrity checks and metadata durability.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
