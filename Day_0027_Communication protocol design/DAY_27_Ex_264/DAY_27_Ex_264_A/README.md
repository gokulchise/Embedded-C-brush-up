# Exercise 264: Bounded peripheral-ready polling

## Objective
Poll a simulated peripheral ready flag within a fixed number of reads.

## Requirements and explanation
A poll budget ensures termination even if the peripheral never becomes ready. This counts reads, not milliseconds; use a real monotonic clock when an elapsed-time guarantee is required.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
