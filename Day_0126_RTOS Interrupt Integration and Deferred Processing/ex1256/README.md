# Exercise 1256 — Integrated ISR-to-task UART line pipeline

## Practical question and requirements
Serialized ISR/task model: FIFO eight bytes, LF-delimited lines at most four bytes. Drop overlong line through LF. FIFO overflow latches, rejects further input; next task call discards FIFO and partial line, resynchronizes at later LF. Callback borrowed line valid only during call. No reentry or concurrent calls.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
