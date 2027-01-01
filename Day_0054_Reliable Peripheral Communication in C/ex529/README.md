# Exercise 529 — Half-duplex transmit turnaround and line ownership

## Question / requirements
Model RX, TX and GUARD states. Keep the transmit driver enabled until shift-register completion, then wait 2 ticks before releasing the line. Test wraparound.

## Explanation
TX buffer empty is not equivalent to transmission complete. The guard is an exercise-defined hold time, not a universal RS-485 timing requirement.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
