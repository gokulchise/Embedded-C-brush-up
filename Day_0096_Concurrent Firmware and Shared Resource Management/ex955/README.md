# Exercise 955 — Concurrent SPSC ring stress test

## Practical question
Implement and verify concurrent spsc ring stress test.

## Requirements and contract
Use the Day 95 ring algorithm with actual producer and consumer threads. Producer retries full, consumer retries empty. Test sequential value order across wrap.

## Complexity
O(1) try operations; retries depend on scheduling.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
