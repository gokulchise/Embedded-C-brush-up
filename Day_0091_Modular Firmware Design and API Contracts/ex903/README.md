# Exercise 903: Versioned configuration interface

## Question and requirements
Validate version and structure size before reading configuration payload.

## Solution
See module.h (interface), module.c (implementation), main.c (test application).

## Contract
Use initialized objects, valid pointer extents and serialized access. No ISR/thread safety is provided. Callbacks must obey their documented contracts.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise`. See output.txt for recorded result. Assertions must remain enabled.
