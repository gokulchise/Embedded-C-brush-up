# Exercise 806 — Capstone: Timer divider selection

## Practical question
Choose prescaler and auto-reload divisors (1..256 each) to minimize exact frequency error for a modeled timer clock. Reject invalid requests.

## Complexity
O(P) candidates (at most two per prescaler), O(1) space; brute-force test O(PA).

## Verification
Run the program with assertions enabled. See output.txt for the recorded host run. Inputs and extent assumptions are defined by the standalone test harness.
