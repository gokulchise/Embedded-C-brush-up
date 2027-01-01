# Exercise 395 — Generated protocol layout and compile-time field extents

**Objective and requirement:** Generate packed wire offsets using a field list and validate extents, widths and non-overlap by requiring a contiguous layout.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DBAD_EXTENT -c main.c` must fail.
