# Exercise 1034: Fault severity escalation

## Practical question
Escalate mode from normal to degraded on warning, to locked on critical or repeated warning. Reset only when inputs clear and explicit authorization is given.

## Complexity
O(1).

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
