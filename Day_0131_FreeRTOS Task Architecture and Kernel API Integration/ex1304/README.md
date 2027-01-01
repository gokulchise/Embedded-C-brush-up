# Exercise 1304: Stack high-water reporting

## Practical question
Query the current task stack high-water mark in StackType_t units. Do not equate this with verified hardware stack protection.

## Expected kernel demonstration output (not measured here)
Reported unused stack units: port dependent

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
