# Exercise 948 — Concurrent saturating counter

## Practical question
Implement and verify concurrent saturating counter.

## Requirements and contract
Four threads each attempt 1000 increments. CAS retries on contention; saturate at 255.

## Complexity
O(1) uncontended; not wait-free.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
