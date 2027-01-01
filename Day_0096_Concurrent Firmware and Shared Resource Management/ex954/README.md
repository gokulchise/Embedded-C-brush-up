# Exercise 954 — Generation-checked shared peripheral lease

## Practical question
Implement and verify generation-checked shared peripheral lease.

## Requirements and contract
Mutex serializes lease acquisition and release. Only matching active token can release. No token reuse on counter exhaustion. No access after release.

## Complexity
O(1) excluding mutex wait.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
