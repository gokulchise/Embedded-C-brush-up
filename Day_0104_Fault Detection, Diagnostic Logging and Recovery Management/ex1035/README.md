# Exercise 1035: CRC-protected retained reset record

## Practical question
Encode reset cause and 16-bit count into five bytes with version and CRC-8 polynomial 0x07. Reject corrupt records and preserve output.

## Complexity
O(1) fixed record.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
