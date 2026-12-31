# Exercise 259: Mixed read/write and W1C register composition

## Objective
Compose a safe write word for a register with RW and W1C fields.

## Requirements and explanation
Bits 1:0 are RW, 5:4 W1C, and remaining bits are modeled as unaffected with zero-safe writes. Never replay pending W1C flags from a read snapshot unless explicitly acknowledging them.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
