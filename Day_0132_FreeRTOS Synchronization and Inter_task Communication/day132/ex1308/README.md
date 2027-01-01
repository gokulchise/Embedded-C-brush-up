# Exercise 1308: Queue peek and occupancy

## Practical question
Peek without consuming, then receive and check occupancy.

## Expected kernel demonstration output (not measured here)
Peek preserves occupancy; receive consumes item

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
