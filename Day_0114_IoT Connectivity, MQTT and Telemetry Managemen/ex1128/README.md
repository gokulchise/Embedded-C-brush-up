# Exercise 1128 — Restricted MQTT topic validation

## Practical question and requirements
Validate a nonempty application topic of up to 32 bytes using a conservative ASCII subset: letters, digits, slash, underscore, hyphen. Reject wildcards and NUL.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
