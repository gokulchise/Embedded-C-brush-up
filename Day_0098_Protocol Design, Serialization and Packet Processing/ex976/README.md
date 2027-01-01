# Exercise 976 — Integrated framed UART command service

## Practical question
Receive zero-delimited COBS frames encoding five raw bytes: version=1, sequence, command argument (0..100), CRC16 high/low. Validate COBS, exact decoded length, CRC and argument before applying. Model setpoint command as state update. Cache most recent accepted sequence and argument: identical replay returns REPLAY, conflicting same sequence rejects. Oversized bodies discarded through delimiter. Fixed buffer, no side effects on invalid frames. Stop-and-wait session only; no authentication or general anti-replay security.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) per byte with fixed six-byte frame body; CRC and COBS decoding bounded by five raw bytes.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
