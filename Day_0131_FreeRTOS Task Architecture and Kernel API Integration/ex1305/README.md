# Exercise 1305: Task state inspection

## Practical question
Compare supervisor RUNNING state with a created lower-priority READY task and an explicitly SUSPENDED task.

## Expected kernel demonstration output (not measured here)
RUNNING, READY, SUSPENDED checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
