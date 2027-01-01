# Exercise 1302: Runtime task priority

## Practical question
Change a lower-priority task from priority 1 to 2 and back without preempting the supervisor.

## Expected kernel demonstration output (not measured here)
Priority changes 1 -> 2 -> 1 checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
