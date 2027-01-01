# Exercise 1297: Static task creation

## Practical question
Create a lower-priority worker with application-owned stack and TCB. Validate its handle, name and priority before deleting it.

## Expected kernel demonstration output (not measured here)
Static task descriptor checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
