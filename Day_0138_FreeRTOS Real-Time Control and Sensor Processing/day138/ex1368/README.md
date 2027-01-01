# Exercise 1368: Calibrated fixed-point ADC conversion

## Practical question
Convert ADC count to mV with gain in per mille and signed offset; saturate output 0–3300 mV.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
