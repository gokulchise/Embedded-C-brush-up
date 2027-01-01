# Exercise 544 — Copy-before-erase garbage collection

## Question / requirements
Model two pages with committed generation and payload. Copy live data to an erased destination, verify, commit, then erase old page. Simulate reset at each operation boundary.

## Explanation
Erase old data only after the replacement is verified and committed. The model assumes separate erase domains and reset at operation boundaries.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
