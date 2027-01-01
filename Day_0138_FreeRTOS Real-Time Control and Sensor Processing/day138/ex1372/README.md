# Exercise 1372: Qualified hysteretic process alarm

## Practical question
Require three consecutive high samples to activate and two consecutive low samples to clear; intermediate samples reset qualification.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
