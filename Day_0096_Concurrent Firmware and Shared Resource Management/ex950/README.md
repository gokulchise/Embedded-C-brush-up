# Exercise 950 — Mutex-protected coherent measurement snapshot

## Practical question
Implement and verify mutex-protected coherent measurement snapshot.

## Requirements and contract
Update two related fields while holding one mutex; snapshot reads both under same lock. No concurrent destroy.

## Complexity
O(1) work excluding lock wait.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
