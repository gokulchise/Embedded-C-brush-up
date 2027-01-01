# Exercise 588 — Calibrated ADC conversion with checked publication

## Question
Convert a 12-bit ADC code to millivolts using a 3300 mV reference, then apply a signed calibration offset from -100 to +100 mV. Reject results outside 0–3300 mV.

## Explanation
An ADC code is not a physical voltage until the reference, resolution and calibration are applied. This illustrative endpoint model maps 0 to 0 mV and 4095 to 3300 mV. Round the rational conversion to the nearest integer before adding the offset. Use a wide intermediate and signed arithmetic for the calibration, then range-check before converting to unsigned storage. Rejection is distinct from clamping: it preserves evidence of an invalid measurement.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_60.pdf, numbered code listings.
