# Exercise 1355: FreeRTOS periodic heartbeat worker

## Practical question
Create a periodic static task that reports healthy work completion to supervisor via a queue. Supervisor receives three ordered records with finite timeout. Requires scheduler.

## Verification
Compile-only against mock declarations. Expected behavior in source; real execution not verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
