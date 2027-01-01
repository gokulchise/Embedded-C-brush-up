# Exercise 1299: Checked millisecond-to-tick conversion

## Practical question
Round up nonzero millisecond delays at arbitrary tick rates; reject overflow; zero milliseconds maps to zero.

## Expected kernel demonstration output (not measured here)
32768 conversion cases; overflow rollback

## Verification
Run against the restricted sequential test double. It does not implement scheduling or real blocking. See output.txt.

Use the shared common/main.c and common/CMakeLists.txt to build the actual FreeRTOS application. See the package README. Do not use mock headers for the real target.
