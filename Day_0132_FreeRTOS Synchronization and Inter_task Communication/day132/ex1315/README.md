# Exercise 1315: Event group ANY and ALL conditions

## Practical question
Set event bits and check wait-any, wait-all and clear-on-exit using zero wait time.

## Expected kernel demonstration output (not measured here)
ANY/ALL and clear-on-exit checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
