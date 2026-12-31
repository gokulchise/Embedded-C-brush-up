# Exercise 265: Ordered peripheral initialization and rollback

## Objective
Initialize clock, configuration and enable stages in order and roll back acquired resources on failure.

## Requirements and explanation
Every successful stage has a corresponding cleanup operation. Faults are modeled as occurring before each stage changes state. Real initialization must account for partially completed operations, and shared clock ownership.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
