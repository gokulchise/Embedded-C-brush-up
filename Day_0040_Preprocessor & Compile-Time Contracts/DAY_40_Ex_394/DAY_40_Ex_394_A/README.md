# Exercise 394 — Compile-out logging and observable side effects

**Objective and requirement:** Disable logging at compile time without evaluating arguments; test both builds.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DLOG_ENABLED=2 -c main.c` must fail.
