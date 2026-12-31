# Exercise 266: Capstone: Register-aware sensor peripheral driver

## Objective
Combine mixed register semantics, bounded readiness and W1C event handling in a simulated sensor driver.

## Requirements and explanation
Implement a register-aware module with RW enable bit 0, W1C flags 4 and 6, and reserved bits preserved by the simulator. Init performs bounded ready polling; on failure disables the sensor. Read acknowledges only observed events, rejects error events and preserves output on failure.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
