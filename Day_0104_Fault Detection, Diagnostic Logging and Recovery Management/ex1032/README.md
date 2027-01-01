# Exercise 1032: Coherent fault freeze frame

## Practical question
Copy the complete measurement snapshot at first fault; reject invalid data and preserve the captured snapshot until cleared.

## Complexity
O(1) fixed record.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
