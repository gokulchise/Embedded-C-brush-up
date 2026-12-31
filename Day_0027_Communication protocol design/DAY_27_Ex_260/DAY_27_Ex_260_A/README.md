# Exercise 260: Read-to-clear status and single-snapshot dispatch

## Objective
Dispatch multiple events from one destructive register read.

## Requirements and explanation
Reading consumes pending status. Capture once, then dispatch every relevant bit from the snapshot. Re-reading for each event would lose information.

## Build and run
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise
./exercise
```

See output.txt for the actual host test output. All hardware behavior is simulated; no physical peripheral is accessed.
