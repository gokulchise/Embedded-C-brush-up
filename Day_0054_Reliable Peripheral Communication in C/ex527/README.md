# Exercise 527 — UART frame duration and timeout planning

## Question / requirements
Compute ceiling transmission time in microseconds for N characters, using the total bits per character including start, parity and stop bits. Reject zero baud, invalid framing and overflow.

## Explanation
8N1 uses ten bits per character. Add separately budgeted peripheral and scheduling latency to the wire time; baud alone is not an end-to-end timeout.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
