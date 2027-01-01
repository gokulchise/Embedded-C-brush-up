# Exercise 1016 — A/B trial boot and rollback supervisor

## Practical question
Maintain a confirmed fallback, stage an authenticated higher-version candidate, reserve up to three trial attempts before boot, confirm only a healthy current token, and roll back after exhaustion. Commit failure must prevent boot authorization or confirmation. All persistent state is modeled as atomic; no actual flash or cryptography.

## Complexity
O(1) per operation.

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
