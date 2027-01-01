# Exercise 958 — UART line collector with overflow resynchronization

## Practical question
Collect LF-terminated binary lines of at most eight bytes; emit on LF, including empty lines. Drop oversized lines until LF. Output is borrowed from collector until next call; no C-string assumption.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) per byte; eight-byte buffer.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
