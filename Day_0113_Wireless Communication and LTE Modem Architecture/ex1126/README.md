# Exercise 1126 — LTE modem readiness supervisor

## Practical question and requirements
Model staged modem readiness: sync, SIM ready, registration, packet data ready. Each stage has 10-tick deadline; link loss or failed event enters backoff. Events are abstract backend results, not real modem commands.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
