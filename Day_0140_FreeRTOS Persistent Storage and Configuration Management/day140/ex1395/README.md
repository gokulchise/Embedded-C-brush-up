# Exercise 1395: FreeRTOS configuration owner task

## Practical question and requirements
Static queue carries revision-checked updates to single owner; return results to caller. Actual scheduling required; no flash.

## Verification
Compile-only against mock declarations. Real scheduler execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
