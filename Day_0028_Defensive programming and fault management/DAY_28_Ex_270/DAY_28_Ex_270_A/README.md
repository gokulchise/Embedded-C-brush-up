# Exercise 270: SPI full-duplex clocking and dummy bytes

## Objective
Read a sensor by transmitting command and dummy bytes to generate SPI clock cycles.

## Requirements and explanation
SPI shifts transmit and receive data simultaneously. The response to a command may be irrelevant; additional dummy bytes generate clocks for response data. The command and dummy byte are illustrative device-specific choices.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
