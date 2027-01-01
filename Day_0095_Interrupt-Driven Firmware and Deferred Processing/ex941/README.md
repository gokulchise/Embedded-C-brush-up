# Exercise 941 — Ping-pong buffer ownership

## Practical question
Implement and verify ping-pong buffer ownership.

## Requirements and contract
Two fixed buffers; FREE -> FILL -> READY -> READ -> FREE. Single serialized context. Reject invalid transitions and never overwrite unread data.

## Complexity
O(1), two slots.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
