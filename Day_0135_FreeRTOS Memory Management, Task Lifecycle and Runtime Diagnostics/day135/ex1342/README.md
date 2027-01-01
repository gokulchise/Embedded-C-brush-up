# Exercise 1342: Supervised task deletion

## Practical question
Worker completes resource cleanup and self-suspends. Supervisor waits for acknowledgment, then deletes the non-running worker. Never query deleted handle or reuse storage in demo.

## Verification
Compile-only against mock declarations. Expected behavior in source; real execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
