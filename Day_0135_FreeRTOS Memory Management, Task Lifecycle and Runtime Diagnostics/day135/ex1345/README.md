# Exercise 1345: Task runtime diagnostic snapshot

## Practical question
Use vTaskGetInfo() with trace facility enabled; report task name, priority and state. No fabricated runtime statistics.

## Verification
Compile-only against mock declarations. Expected behavior in source; real execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
