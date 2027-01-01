# Exercise 916: Capstone: injected sensor acquisition service

## Question and requirements
Implement nonblocking periodic ADC sampling using injected tick/ADC callbacks, freshness and failure accounting. No catch-up bursts.

## Solution
See module.h (interface), module.c (implementation), main.c (test application).

## Contract
Use initialized objects, valid pointer extents and serialized access. No ISR/thread safety is provided. Callbacks must obey their documented contracts. Tick-based age checks require observation before a full uint32_t wrap; for latest(), discard stale state before full wrap. The acquisition timestamp is the tick at which the read begins.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise`. See output.txt for recorded result. Assertions must remain enabled.
