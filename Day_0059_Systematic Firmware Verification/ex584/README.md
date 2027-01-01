# Exercise 584 — Mutation testing of threshold boundary coverage

## Question
Use a small test suite to distinguish the correct threshold policy from deliberately faulty variants. Determine which test detects each mutation.

## Explanation
Mutation testing checks the sensitivity of tests by intentionally altering a program. A mutant is killed when at least one test observes a different result from the specified behavior. Here the correct policy is x >= 100. The mutants use a strict comparison, shift the threshold down, or invert the decision. Values immediately below, equal to and above the threshold detect all three non-equivalent mutants. A surviving mutant can indicate a missing test or an equivalent implementation.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
