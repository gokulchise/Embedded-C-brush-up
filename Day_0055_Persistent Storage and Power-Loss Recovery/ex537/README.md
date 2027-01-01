# Exercise 537 — Flash geometry and program-unit planning

## Question / requirements
Model 256-byte flash, 64-byte erase pages and 4-byte programming units. Validate address and length; identify page range.

## Explanation
This uniform geometry is a teaching model; STM32F407 flash sectors are not uniform and actual programming constraints depend on voltage and device configuration.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
