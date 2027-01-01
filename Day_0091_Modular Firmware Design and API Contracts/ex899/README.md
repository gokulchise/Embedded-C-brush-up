# Exercise 899: Opaque handle with private fixed pool

## Question and requirements
Use an incomplete public type and a private fixed two-instance pool. Reject exhausted allocation; handles expire at release.

## Solution
See module.h (interface), module.c (implementation), main.c (test application).

## Contract
Use initialized objects, valid pointer extents and serialized access. No ISR/thread safety is provided. Callbacks must obey their documented contracts. Only pass live acquired handles; stale handles must never be reused after release. The pool is module-owned, not caller-owned.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise`. See output.txt for recorded result. Assertions must remain enabled.
