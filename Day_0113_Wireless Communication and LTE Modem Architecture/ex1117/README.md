# Exercise 1117 — Bounded AT line collector

## Practical question and requirements
Collect LF-terminated ASCII lines, ignoring CR; discard overflow until LF. Read completed text before feeding more bytes.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
