# Exercise 1136 — Integrated QoS 1 telemetry outbox

## Practical question and requirements
Maintain four queued ADC values and one in-flight publication. Poll returns one transport-send request; caller must disconnect on send failure or uncertain transmission; success is acknowledged by PUBACK. Matching PUBACK removes head. Resume persistent session with same ID and DUP=1; lost session republish with new ID and DUP=0 (application duplicates possible). RAM only; serialized callbacks.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
