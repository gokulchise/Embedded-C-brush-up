# Exercise 1310: Binary semaphore

## Practical question
Verify a static binary semaphore starts empty, accepts one give, rejects repeated give when full, and allows one take.

## Expected kernel demonstration output (not measured here)
Binary semaphore empty/full transitions checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
