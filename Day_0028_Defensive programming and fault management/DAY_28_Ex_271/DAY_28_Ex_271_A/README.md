# Exercise 271: I2C seven-bit addresses and wire encoding

## Objective
Convert a validated seven-bit I2C target address to write and read address bytes.

## Requirements and explanation
Accept ordinary unreserved 7-bit addresses 0x08–0x77. The wire address byte shifts the address left once and inserts the direction bit. Most controller APIs accept a 7-bit address directly; do not shift twice.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
