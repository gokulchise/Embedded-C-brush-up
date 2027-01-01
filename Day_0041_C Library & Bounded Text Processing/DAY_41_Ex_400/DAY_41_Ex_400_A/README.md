# Exercise 400 — Strict unsigned decimal parsing with strtoul()

**Objective and requirement:** Accept decimal digits only, bounded to UINT32_MAX; reject signs, spaces, overflow and suffixes.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.
