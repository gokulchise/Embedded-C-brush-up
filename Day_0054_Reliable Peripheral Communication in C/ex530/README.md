# Exercise 530 — SPI multi-segment transaction and chip-select lifetime

## Question / requirements
Perform three SPI segments with CS asserted once. On any segment failure, deassert CS and report failure.

## Explanation
Some peripherals require one uninterrupted CS assertion for command, address and data. The mock callback is synchronous and terminates before CS release.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
