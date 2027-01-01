# Exercise 515 — Round-robin deferred event dispatch and fairness

## Question
Select ready sources from a rotating index. Test all sources and a sparse readiness mask.

## Explanation
Each selection advances the cursor. Readiness is sampled in a single context.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
