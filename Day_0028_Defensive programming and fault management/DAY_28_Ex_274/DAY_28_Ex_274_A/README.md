# Exercise 274: DMA buffer ownership and cancellation acknowledgment

## Objective
Prevent CPU buffer reuse until DMA completion or acknowledged cancellation.

## Requirements and explanation
CPU accesses are rejected during DMA ownership and cancellation pending. Cancellation acknowledgment represents a verified quiescent DMA channel. A real DMA implementation also needs appropriate interrupt handling, memory barriers and cache maintenance when applicable.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
