# Exercise 569 — Typed electrical power with checked narrowing

## Question
Implement a typed voltage-times-current interface. Inputs are unsigned millivolts and milliamperes; return milliwatts rounded down, with a range check before conversion to uint32_t.

## Explanation
Dimensional analysis is useful for detecting firmware conversion errors. Millivolts multiplied by milliamperes yields microwatts, so divide by 1000 to obtain milliwatts. Widen at least one operand to uint64_t before multiplying: the product of two uint32_t values fits in uint64_t, but not always uint32_t. A distinct power wrapper makes the output unit explicit. Reject a result exceeding UINT32_MAX rather than silently wrapping. Rounding down is specified here; a measurement or billing system may need a different rule.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
