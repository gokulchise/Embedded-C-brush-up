# Exercise 389 — Compile-time register-layout contracts

**Objective and requirement:** Model a register block with a reserved word and verify offsets and size at compile time.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DBAD_LAYOUT -c main.c` must fail.
