# Exercise 576 — Capstone: Typed measurement and power-monitor pipeline

## Question
Implement a complete DC sensor pipeline that receives raw signed microvolts and microamperes, converts them to typed units, computes power, and publishes a coherent measurement with an exact over-budget flag. Reject invalid input and preserve the previous snapshot.

## Explanation
The pipeline has two separate obligations: validating measurement domains and applying the power policy. Raw samples are signed int32_t values; accepted voltage is 0 to 5,000,000 microvolts and accepted current is 0 to 2,000,000 microamperes. The published voltage and current are truncated to millivolts and milliamperes. Compute power from the original raw values, not the truncated unit values: microvolts times microamperes yields picowatts. Divide by 1,000,000,000 to publish milliwatts. Compare the original product against a milliwatt budget scaled to picowatts, so a fractional excess cannot disappear. A valid over-budget measurement is still published with an alarm; invalid measurements are rejected without modifying the previous snapshot.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
