# Exercise 1303: Task suspension and resume

## Practical question
Suspend and resume an explicitly managed lower-priority task. Check state and do not use suspension as a mutex.

## Expected kernel demonstration output (not measured here)
Suspend and resume checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
