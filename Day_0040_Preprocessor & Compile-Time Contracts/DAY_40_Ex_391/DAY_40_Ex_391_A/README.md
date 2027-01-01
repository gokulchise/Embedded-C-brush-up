# Exercise 391 — Configuration dependencies and compile-time capacity checks

**Objective and requirement:** Require a bus when a sensor is enabled and bound channel count to available storage.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.

Negative build: `gcc -std=c11 -DBUS=0 -c main.c` must fail.
