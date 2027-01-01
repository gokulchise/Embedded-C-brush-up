# Exercise 949 — Release-acquire single-slot mailbox

## Practical question
Implement and verify release-acquire single-slot mailbox.

## Requirements and contract
Single producer and consumer, ownership passes through full flag. Producer cannot overwrite full slot, consumer cannot read empty. Release/acquire in both directions.

## Complexity
O(1) try operations.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
