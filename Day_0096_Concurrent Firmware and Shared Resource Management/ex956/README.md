# Exercise 956 — Concurrent multi-producer diagnostic event queue

## Practical question
Implement and verify concurrent multi-producer diagnostic event queue.

## Requirements and contract
Two concurrent producers and one consumer. Fixed eight-entry FIFO protected by one mutex. Try-post rejects full or closed; try-pop preserves output when empty. Producers retry until accepted. Close only after producers join; destroy only after all users stop. The retry loop is a host test, not ISR code.

## Complexity
O(1) queue work excluding mutex wait; no starvation guarantee.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
