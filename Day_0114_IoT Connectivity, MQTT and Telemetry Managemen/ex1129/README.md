# Exercise 1129 — MQTT QoS 0 PUBLISH encoder

## Practical question and requirements
Encode a QoS 0 non-retained PUBLISH with fixed topic sensor/raw, payload 0..32 bytes, one-byte Remaining Length. Reject insufficient output capacity.

## Answer
See module.h (API), module.c (implementation), and main.c (test). Initialize state objects to zero unless otherwise specified; use valid pointers and serialized calls. Buffers must have documented extents.

## Verification
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`. Compare with output.txt.

## Scope
Host-side educational subset. No physical modem, TCP/TLS, broker or target timing is implemented. Tick comparisons require elapsed time below a full counter wrap.
