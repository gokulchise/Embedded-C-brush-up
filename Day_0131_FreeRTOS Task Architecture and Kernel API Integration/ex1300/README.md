# Exercise 1300: Relative task delay

## Practical question
Use vTaskDelay and elapsed unsigned tick arithmetic. Check minimum logical elapsed time, not exact wall time.

## Expected kernel demonstration output (not measured here)
8 relative delays checked

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
