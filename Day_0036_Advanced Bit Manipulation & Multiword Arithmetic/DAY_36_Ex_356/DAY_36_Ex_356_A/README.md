# Exercise 356 — Capstone: Transactional 48-bit pulse counter

## Question
Represent a 48-bit counter using a uint16_t high word and uint32_t low word. Add pulses transactionally, report overflow and support big-endian snapshots.

## Explanation
Propagate carry into the high word and reject overflow before changing state. Encode six bytes explicitly.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
