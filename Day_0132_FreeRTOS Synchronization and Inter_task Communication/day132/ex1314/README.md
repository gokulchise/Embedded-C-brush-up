# Exercise 1314: Counting direct-to-task notification

## Practical question
Send three notification increments to the current task, take one and then clear the remaining count.

## Expected kernel demonstration output (not measured here)
Notification counts returned: 3, 2, 0

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
