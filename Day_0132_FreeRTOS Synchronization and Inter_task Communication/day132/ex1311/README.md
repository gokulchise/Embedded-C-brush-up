# Exercise 1311: Counting semaphore credits

## Practical question
Manage three static resource credits with initial count two; test empty and full conditions.

## Expected kernel demonstration output (not measured here)
Counting semaphore capacity 3 checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
