# Exercise 272: I2C combined register read and bus cleanup

## Objective
Implement an I2C register read using a repeated START and STOP cleanup.

## Requirements and explanation
Simulate an acquired bus, register pointer write, repeated START, ACK of first received byte, NACK of last byte and STOP. All failures trigger cleanup in this model. Real arbitration loss, stuck bus and STOP failure require controller-specific ownership and recovery rules.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
