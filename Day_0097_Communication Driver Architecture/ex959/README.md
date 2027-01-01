# Exercise 959 — RS485 transmit turnaround state machine

## Practical question
Model DE assertion on start, wait for physical transmitter complete (not TX buffer empty), then hold DE for two ticks before release. A five-tick transmit timeout enters FAULT and drops DE. Tick observation intervals must be shorter than one full wrap. This is a logical model, not a physical bus timing guarantee.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) per invocation.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
