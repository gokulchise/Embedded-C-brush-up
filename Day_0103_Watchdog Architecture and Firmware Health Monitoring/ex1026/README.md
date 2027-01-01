# Exercise 1026: Epoch-based window watchdog supervisor

## Practical question
Collect three task votes tagged with the current epoch. Feed once all votes arrive and elapsed time is in [3,8). Latch late or failed feed, reject old epochs, inhibit on critical fault. Epoch exhaustion fails closed. Backend callback must be bounded and non-reentrant.

## Complexity
O(1) per vote or service call.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
