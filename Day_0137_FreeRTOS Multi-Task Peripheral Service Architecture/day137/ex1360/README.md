# Exercise 1360: Queued request deadline admission

## Practical question
Reject expired requests before initiating peripheral work. Use unsigned elapsed time; assume less than one full wrap.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
