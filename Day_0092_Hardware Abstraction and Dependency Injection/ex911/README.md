# Exercise 911: Partial UART write adapter

## Question and requirements
Send a bounded frame through a backend that may accept only part of each request; return progress, reject invalid reports.

## Solution
See module.h (interface), module.c (implementation), main.c (test application).

## Contract
Use initialized objects, valid pointer extents and serialized access. No ISR/thread safety is provided. Callbacks must obey their documented contracts. An invalid progress report is a backend contract violation; do not retry blindly because actual transmission state is unknown.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise`. See output.txt for recorded result. Assertions must remain enabled.
