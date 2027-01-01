# Exercise 1009 — Injected authenticated-image verifier

## Practical question
Fail closed unless an injected trusted verifier confirms the exact image and manifest bytes. Test only adapter behavior with a mock, not cryptography.

## Complexity
O(1) adapter plus verifier.

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
