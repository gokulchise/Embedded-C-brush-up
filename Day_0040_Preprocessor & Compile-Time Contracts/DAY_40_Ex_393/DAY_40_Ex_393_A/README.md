# Exercise 393 — Type-constrained generic interface with no default

**Objective and requirement:** Select typed functions via C11 generic selection, evaluate arguments once and reject unsupported pointer types.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DBAD_TYPE -c main.c` must fail.
