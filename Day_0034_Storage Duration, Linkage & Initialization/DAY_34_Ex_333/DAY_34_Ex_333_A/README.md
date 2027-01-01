# Exercise 333 — Thread-local storage and independent object instances

Objective and requirements: Use C11 _Thread_local storage in two POSIX threads; verify independent counts and unchanged main-thread state.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
