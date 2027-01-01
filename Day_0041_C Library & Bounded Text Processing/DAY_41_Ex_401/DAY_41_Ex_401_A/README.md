# Exercise 401 — Finite floating-point parsing with strtod()

**Objective and requirement:** Parse a bounded decimal number in the C locale, rejecting nonfinite, range errors, hex, spaces and trailing bytes.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.
