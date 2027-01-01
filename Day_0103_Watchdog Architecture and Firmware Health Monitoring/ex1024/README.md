# Exercise 1024: Dependency health propagation

## Practical question
Propagate failure along a fixed dependency graph: module 1 and 2 depend on 0; module 3 depends on 1 and 2.

## Complexity
O(1) for four nodes.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
