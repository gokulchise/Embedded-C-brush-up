# Exercise 366 — Capstone: Transactional binary32 sensor decoder

## Question
Decode a four-byte big-endian IEEE 754 binary32 sensor measurement. Accept only finite values in [-40,125] degrees Celsius, normalize signed zero, and preserve last accepted output on rejection.

## Explanation
Assemble raw bits with unsigned shifts, reject exponent 255 before conversion, memcpy into float on a checked binary32 ABI, apply range policy and commit only on success.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
