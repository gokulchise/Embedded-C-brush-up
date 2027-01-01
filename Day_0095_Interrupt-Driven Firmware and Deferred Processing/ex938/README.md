# Exercise 938 — Saturating atomic occurrence counter

## Practical question
Implement and verify saturating atomic occurrence counter.

## Requirements and contract
Use CAS to saturate at 255. Foreground atomically drains count. No wrap; excess occurrences intentionally lost.

## Complexity
O(1) without contention; CAS retries unbounded under contention.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
