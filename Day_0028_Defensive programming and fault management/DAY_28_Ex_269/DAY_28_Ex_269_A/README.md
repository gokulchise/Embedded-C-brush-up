# Exercise 269: SPI chip-select lifecycle and cleanup

## Objective
Assert chip select, transfer bytes and deassert chip select on every acquired transaction exit.

## Requirements and explanation
A transaction that acquired CS releases it on all exits; a rejected busy request must not release somebody else’s CS. The simulator models transfers as synchronous and quiescent after each operation.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
