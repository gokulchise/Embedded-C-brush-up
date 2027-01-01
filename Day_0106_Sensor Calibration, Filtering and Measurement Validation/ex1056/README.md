# Exercise 1056 — Integrated calibrated sensor processing service

## Practical question
Validate raw ADC, convert to mV with configurable gain in mV per 1000 counts and signed offset; median of three calibrated readings (startup uses available latest until three); apply hysteresis to filtered mV; invalid samples preserve state. Valid gain 1..1000, offset -100..100; reject calibrated values outside 0..5000. State zero-initialized via init.

## Implementation
Implement the API in `module.h` using `module.c`. Test through `main.c`. All objects must be initialized; calls are serialized; callback output is valid only upon reported success.

Complexity: O(1) per operation.

## Verification
Compile with C11 and keep assertions enabled. Run the program and compare against `output.txt`.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -lm -o exercise
./exercise
```

Host model only; sensor-specific electrical and timing behavior is not tested.
