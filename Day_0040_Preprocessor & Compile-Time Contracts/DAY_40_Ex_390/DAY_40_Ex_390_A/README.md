# Exercise 390 — Value-based feature flags and invalid-build rejection

**Objective and requirement:** Accept only numeric flag values 0 or 1; compile feature implementation out at zero.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DFEATURE=2 -c main.c` must fail.
