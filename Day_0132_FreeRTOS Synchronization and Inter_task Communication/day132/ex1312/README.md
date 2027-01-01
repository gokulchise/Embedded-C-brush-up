# Exercise 1312: Mutex-protected configuration

## Practical question
Guard a coherent gain/revision update and snapshot with a static mutex. Validate gain before acquiring. Task context only.

## Expected kernel demonstration output (not measured here)
Coherent configuration: gain=800 revision=1

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
