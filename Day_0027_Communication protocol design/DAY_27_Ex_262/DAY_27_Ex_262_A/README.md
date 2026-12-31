# Exercise 262: Set and clear aliases versus read-modify-write

## Objective
Demonstrate how set/clear register aliases avoid lost unrelated-bit updates.

## Requirements and explanation
Alias operations are modeled as indivisible device actions in a sequential interleaving demonstration. STM32 GPIO BSRR is an example of an atomic set/reset interface; the simulator itself is not thread-safe.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
