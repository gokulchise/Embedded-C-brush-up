# Exercise 542 — Readback verification and commit ordering

## Question / requirements
Program a record body, verify readback, then write a separate commit byte. Inject a body mismatch and a marker-write failure.

## Explanation
Never publish a record before its body is verified. The simulator assumes erased slots and a separate marker program operation. Real hardware requires status and readback checks for all operations.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
