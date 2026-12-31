# Exercise 268: UART receive error and frame resynchronization

## Objective
Recover delimiter-framed UART messages after a receive error or overflow.

## Requirements and explanation
Discard incomplete data on framing/parity/overrun error or overflow and wait for a clean delimiter. Payload excludes the delimiter in this simplified protocol; use byte escaping or a different framing scheme for arbitrary binary payloads.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
