# Exercise 786 — Capstone: streaming multi-signature UART detector

## Practical question
Detect OK, ERROR and READY anywhere in a UART byte stream, including arbitrary chunk boundaries; emit a bitmask of signatures ending at each byte. No buffer for the full stream.

## Design and complexity
Parallel KMP state per fixed signature, O(KN + total pattern lengths) time and O(total pattern lengths) state. This is substring recognition, not a full AT parser.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
