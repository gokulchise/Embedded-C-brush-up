# Exercise 1119 — Signal quality parser

## Practical question and requirements
Parse the restricted +CSQ: rssi,ber format. Accept RSSI 0..31 or 99 and BER 0..7 or 99. Preserve outputs on failure.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
