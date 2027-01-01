# Exercise 1313: Recursive mutex balance

## Practical question
Take a recursive mutex twice from its owner and release it twice using the recursive API.

## Expected kernel demonstration output (not measured here)
Recursive acquisition/release balance checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
