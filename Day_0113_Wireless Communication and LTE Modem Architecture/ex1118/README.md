# Exercise 1118 — AT final response classifier

## Practical question and requirements
Classify complete NUL-terminated lines as OK, ERROR, extended error, registration-prefixed line (requires command context to distinguish URC from query response) or other. Do not infer success from a substring.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
