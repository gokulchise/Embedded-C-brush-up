# Exercise 267: UART partial writes and transmit progress

## Objective
Resume a bounded UART transmission from the first unsent byte.

## Requirements and explanation
Track bytes actually accepted by the simulated transport. Handle zero progress, partial acceptance and a definite failure without duplicating accepted bytes. The caller owns the source buffer until completion; accepted bytes are not necessarily physically transmitted.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
