# Exercise 513 — Ping-pong buffer ownership and deferred processing

## Question
Model two buffers with FREE, FILLING, READY and READING ownership states. Reject premature reuse.

## Explanation
A buffer is returned to the producer only after foreground consumption. Single-context state model; hardware synchronization not implemented.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
