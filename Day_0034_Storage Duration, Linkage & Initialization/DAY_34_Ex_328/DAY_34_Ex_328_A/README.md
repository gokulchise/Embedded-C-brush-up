# Exercise 328 — Tentative definitions and explicit initialization

Objective and requirements: Demonstrate repeated tentative definitions in one translation unit, zero initialization and a single external definition. Build with -fno-common.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
