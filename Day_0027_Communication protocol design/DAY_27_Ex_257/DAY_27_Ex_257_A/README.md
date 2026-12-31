# Exercise 257: Register access permissions and reserved bits

## Objective
Implement a masked update of a simulated read/write register.

## Requirements and explanation
Only bits 3:0 are writable. Reject masks outside that range and values outside the mask. Preserve all other bits. This is a plain RW register model, not a general hardware reserved-bit write policy.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
