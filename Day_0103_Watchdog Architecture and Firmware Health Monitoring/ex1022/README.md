# Exercise 1022: Reset streak and degraded boot

## Practical question
Count consecutive watchdog resets with saturation; enter degraded mode at three; clear streak only on explicit healthy boot confirmation.

## Complexity
O(1).

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
