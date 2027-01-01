# Exercise 1127 — MQTT Remaining Length codec

## Practical question and requirements
Encode and decode MQTT 3.1.1 Remaining Length (0..268435455), one to four bytes. Reject incomplete or nonminimal encodings (local strict policy).

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
