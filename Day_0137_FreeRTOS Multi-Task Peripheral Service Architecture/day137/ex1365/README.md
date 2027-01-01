# Exercise 1365: Peripheral owner task request-response

## Practical question
Create one static worker owning a simulated bus. Supervisor sends six typed requests, receives matched replies; finite waits, no pointers in messages.

## Verification
Compile-only against mock declarations. Real scheduler execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
