# Exercise 1301: Phase-preserving periodic task

## Practical question
Use xTaskDelayUntil with one persistent phase variable. Verify phase increment independently of actual wake latency.

## Expected kernel demonstration output (not measured here)
8 periodic phase increments checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
