# Exercise 519 — Cache-line maintenance range planning

## Question
Round an address range outward to 32-byte cache line boundaries. Reject integer overflow.

## Explanation
The planner calculates an interval only; cache operations and neighboring-object ownership require architecture-specific treatment. STM32F407 has no Cortex-M7-style data cache.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
