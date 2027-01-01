# Exercise 568 — Checked microvolt-to-millivolt rounding

## Question
Convert a signed microvolt measurement into signed millivolts using nearest rounding, with ties away from zero. Reject a result outside the int16_t range and preserve output on failure.

## Explanation
Unit conversion is an interface policy, not just a division. C signed integer division truncates toward zero; the remainder retains the dividend sign. For a divisor of 1000, a remainder at least 500 increments the quotient, and one at most -500 decrements it. Divide first instead of adding a rounding offset to the input, which could overflow. Use int32_t for the quotient and validate the int16_t destination range before narrowing. This gives symmetric nearest rounding and well-defined behavior at INT32_MIN.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
