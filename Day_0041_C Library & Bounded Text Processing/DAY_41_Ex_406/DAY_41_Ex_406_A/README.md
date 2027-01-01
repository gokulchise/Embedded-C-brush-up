# Exercise 406 — Capstone: Bounded diagnostic command and reply service

**Objective and requirement:** Handle exact GET and SET commands with bounded ASCII decimal values 0–3000. Reject invalid requests and insufficient response capacity without changing state.

Compile and run using the parent day directory’s `verify.sh`, or `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -lm -o exercise && ./exercise`. Keep assertions enabled.

See `output.txt` for recorded test results.
