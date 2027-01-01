# Exercise 524 — Generation-tagged asynchronous completion

## Question
Assign a non-repeating generation token to each transfer; reject stale and duplicate completions.

## Explanation
Prevent wrap by refusing new transfers at maximum generation. Tokens do not establish hardware quiescence.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
