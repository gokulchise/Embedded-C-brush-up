# Exercise 396 — Capstone: Generated and validated command registry

**Objective and requirement:** Generate sparse command enum, metadata and dispatch from a single list. Validate payload length and speed; commit only on success.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DBAD_DUP -c main.c` must fail.
