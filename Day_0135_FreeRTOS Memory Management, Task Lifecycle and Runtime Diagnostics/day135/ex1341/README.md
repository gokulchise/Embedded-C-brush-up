# Exercise 1341: Cooperative task shutdown

## Practical question
Create a static worker, request shutdown using a notification, wait for its resource-release acknowledgment via semaphore. Do not recycle its storage.

## Verification
Compile-only against mock declarations. Expected behavior in source; real execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
