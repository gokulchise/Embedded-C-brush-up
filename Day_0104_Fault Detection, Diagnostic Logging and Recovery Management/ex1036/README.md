# Exercise 1036: Integrated fault and recovery supervisor

## Practical question
Track three fault inputs (IDs 0,1 warnings, ID 2 critical). Latch critical inhibit, log rising edges into four-entry overwrite ring, maintain saturated occurrence counts, preserve first fault, and permit authorized reset only when all inputs clear. No automatic actuator restart; permit is a policy result only.

## Complexity
O(1) per update, reset or log read.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
