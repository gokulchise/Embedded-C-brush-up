# Exercise 902: Read-only value snapshots

## Question and requirements
Publish latest samples using copy-out snapshots, not borrowed mutable pointers.

## Solution
See module.h (interface), module.c (implementation), main.c (test application).

## Contract
Use initialized objects, valid pointer extents and serialized access. No ISR/thread safety is provided. Callbacks must obey their documented contracts.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise`. See output.txt for recorded result. Assertions must remain enabled.
