# Exercise 263: Coherent split-counter reading with bounded retries

## Objective
Read a split 32-bit counter using high-low-high snapshots and a bounded retry budget.

## Requirements and explanation
Retry if the high word changes between reads. Assumes the high word cannot make a full revolution during one attempt and that hardware provides compatible independent reads. Output is unchanged on retry exhaustion.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
