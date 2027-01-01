# Exercise 1375: Periodic FreeRTOS sensor-control task

## Practical question
Static periodic worker sends five timestamped simulated ADC samples; supervisor verifies sequence. Real scheduler required.

## Verification
Compile-only against mock declarations. Real scheduler execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
