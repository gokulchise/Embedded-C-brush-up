# Exercise 261: Write-only register shadow and failure handling

## Objective
Track a write-only configuration register with a validated software shadow.

## Requirements and explanation
Update the shadow only after a confirmed successful write. Model failures as definite no-write; an ambiguous transport failure requires marking the shadow unknown and reinitializing or otherwise resynchronizing before using it.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
