# Exercise 942 — DMA completion generation token

## Practical question
Implement and verify dma completion generation token.

## Requirements and contract
Single-context DMA ownership model. Start only when idle; monotonically issue token, reject exhaustion; completion accepts only active token. Cancel requires hardware quiescence before reuse (not modeled).

## Complexity
O(1).

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
