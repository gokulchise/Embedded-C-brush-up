# Exercise 1135 — QoS 1 inflight state machine

## Practical question and requirements
Retain one publication until matching PUBACK. On session-resumed reconnect request retransmission with same identifier and DUP=1. On session loss require explicit application policy; no timer-based retransmit on live connection.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
