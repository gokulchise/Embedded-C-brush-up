# Exercise 575 — Cross-unit configuration constraints and atomic-style commit

## Question
Validate a power-monitor configuration containing a voltage limit in millivolts, a current limit in milliamperes and a maximum power in milliwatts. Require positive limits and require the worst-case product to fit the configured power budget.

## Explanation
Individually valid parameters can form an invalid configuration. This policy requires the product of maximum voltage and current to be no greater than the power limit. Compare in microwatts to avoid rounding down a product just above the permitted threshold. Both the product of uint32_t values and the power budget multiplied by 1000 fit in uint64_t. Validate a complete candidate, then commit it by structure assignment. This provides failure atomicity in a serialized call, not an indivisible hardware or concurrent memory operation.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_58.pdf, numbered code listings.
