# Exercise 945 — Budgeted deferred interrupt processing

## Practical question
Implement and verify budgeted deferred interrupt processing.

## Requirements and contract
ISR publishes event bits atomically; one foreground owner transfers bits to a private backlog and handles at most budget events. Unhandled bits preserved; repeated events coalesce.

## Complexity
O(B) selections with constant-time unsigned bit extraction.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
