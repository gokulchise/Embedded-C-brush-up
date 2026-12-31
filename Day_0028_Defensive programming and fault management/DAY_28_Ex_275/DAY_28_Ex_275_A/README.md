# Exercise 275: Transaction identifiers and stale completions

## Objective
Associate completion notifications with the current transaction ID.

## Requirements and explanation
Reject notifications from retired IDs or completed requests. Refuse ID wrap in this example. Logical cancellation only retires the notification; it does not by itself release physical bus or DMA resources.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
