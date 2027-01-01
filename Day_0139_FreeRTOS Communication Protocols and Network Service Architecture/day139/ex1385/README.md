# Exercise 1385: FreeRTOS network owner task

## Practical question and requirements
Create a static owner task that receives four immutable requests, simulates encoding and returns correlated responses. Actual scheduling required.

## Verification
Compile-only against mock declarations. Real scheduler execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
