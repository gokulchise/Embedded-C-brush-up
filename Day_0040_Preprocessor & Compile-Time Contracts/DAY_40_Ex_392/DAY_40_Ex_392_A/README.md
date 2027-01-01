# Exercise 392 — Sparse command identifiers and duplicate-case validation

**Objective and requirement:** Dispatch sparse wire IDs and use duplicate switch cases to reject conflicting configuration.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DBAD_DUP -c main.c` must fail.
