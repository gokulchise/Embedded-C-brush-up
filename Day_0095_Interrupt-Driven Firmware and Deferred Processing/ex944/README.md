# Exercise 944 — Write-one-to-clear interrupt cause model

## Practical question
Implement and verify write-one-to-clear interrupt cause model.

## Requirements and contract
Model W1C register in serialized code. Snapshot pending bits, inject a new event, acknowledge only handled snapshot. Same-bit repeated events may coalesce.

## Complexity
O(1).

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
