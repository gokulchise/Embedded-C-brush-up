# Exercise 545 — Flash endurance budgeting and write coalescing

## Question / requirements
Given 10,000 erase cycles per page and two alternating pages, calculate theoretical write budget. Coalesce identical values and wait 50 ms after the last actual change before committing.

## Explanation
This budget is illustrative, not an STM32 lifetime specification. Real endurance depends on device ratings, erase distribution, retention and temperature. Deferred writes can be lost on power failure.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
