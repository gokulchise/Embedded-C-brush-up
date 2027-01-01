# Exercise 1121 — APN command construction

## Practical question and requirements
Construct AT+CGDCONT=1,"IP","apn" followed by CR for a restricted nonempty ASCII APN (letters, digits, dot, hyphen; 1..63 bytes). Reject unsafe input and insufficient capacity.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
