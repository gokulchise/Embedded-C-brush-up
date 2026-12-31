# Exercise 258: Write-one-to-clear (W1C) event acknowledgment

## Objective
Clear only selected pending event flags using write-one-to-clear semantics.

## Requirements and explanation
A W1C write clears bits corresponding to ones and leaves zeros unchanged. The simulator uses an AND operation internally; a real W1C register must receive the acknowledgment mask directly, not a read-modify-write.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
