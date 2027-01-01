# Exercise 1358: Static request queue copy semantics

## Practical question
Queue immutable inline payloads by value; modifying producer local storage must not change queued request.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
