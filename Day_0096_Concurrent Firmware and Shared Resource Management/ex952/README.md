# Exercise 952 — Global lock ordering for two resources

## Practical question
Implement and verify global lock ordering for two resources.

## Requirements and contract
Two resource mutexes always acquired in ascending ID order irrespective of transfer direction. Caller guarantees valid IDs and sufficient balance. No destroy during access.

## Complexity
O(1) work excluding lock waits.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
