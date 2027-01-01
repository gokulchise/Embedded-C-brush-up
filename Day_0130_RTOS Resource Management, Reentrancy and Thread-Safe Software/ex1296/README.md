# Exercise 1296 — Concurrent sensor snapshot service

## Practical question and requirements
Mutex-protected sensor data and configuration. Validate ADC and gain, store coherent raw/mV/config revision; configuration changes invalidate old snapshot. Revision compare-and-set; reject stale writers and revision exhaustion. Two writers plus reader; no I/O under lock.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Calls are serialized except exercises explicitly using C11 threads or atomics. Use initialized objects; mutex operations assume a functioning host threading runtime. No access to protected fields outside the API during concurrent use.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -pthread module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
