# Exercise 585 — Build-variant test matrix for configurable firmware

## Question
Create a configurable bounded queue and verify the same behavioral contract with different compile-time capacities.

## Explanation
Configuration changes can reveal hidden assumptions, such as hard-coded ring sizes. Test the same public behavior across multiple valid build configurations. The capacity is a preprocessor parameter, constrained by a static assertion. A count distinguishes empty from full, and modulo arithmetic supports non-power-of-two capacities. The test fills the queue, rejects an extra element and drains it in order repeatedly to exercise index wraparound.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
