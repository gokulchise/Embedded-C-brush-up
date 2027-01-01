# Exercise 1106 — Modbus RTU server capstone

## Practical question
Implement and verify the module.

## Requirements
Process complete RTU ADUs for unit 1, FC03 and FC06, four holding registers; broadcast FC06 writes without response. CRC failures and other addresses silent. Caller provides separate buffers of at least 13 bytes output.

## Complexity
O(N + Q) time for a received ADU of N bytes and Q registers, bounded by 256 and 4 respectively.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
