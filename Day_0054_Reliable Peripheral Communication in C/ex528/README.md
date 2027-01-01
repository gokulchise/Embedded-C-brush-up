# Exercise 528 — UART flow control with hysteresis and headroom

## Question / requirements
For capacity 16, request pause at occupancy 12 and resume at occupancy 6 or less. Reserve four slots for in-flight bytes. Reject impossible occupancy.

## Explanation
The upper threshold leaves capacity for bytes already in flight. Actual headroom must be calculated from remote reaction time, FIFO depth and baud rate.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
