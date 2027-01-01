# Exercise 567 — Distinct unit types versus typedef aliases

## Question
Create voltage and current interfaces that prevent accidentally passing milliamperes to a function expecting millivolts. Explain why plain typedef aliases cannot enforce this.

## Explanation
A typedef introduces another name for an existing type, not a new incompatible type. If both Millivolts and Milliamps are aliases of uint32_t, the compiler permits assignment between them. Two separately declared structure types, even with identical members, are incompatible. Passing a current wrapper to a voltage function violates a C constraint and requires a diagnostic. Wrap domain values in distinct structures and use explicit constructors or checked conversion functions. This creates compile-time separation, not automatic physical accuracy or range validation.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
