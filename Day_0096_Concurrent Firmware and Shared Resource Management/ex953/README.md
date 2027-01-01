# Exercise 953 — Closeable blocking condition-variable mailbox

## Practical question
Implement and verify closeable blocking condition-variable mailbox.

## Requirements and contract
One-slot mailbox, mutex protects state. Send and receive wait on predicates, close wakes all; pending item can drain after close. Never call blocking operations from ISR.

## Complexity
O(1) work excluding wait.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
