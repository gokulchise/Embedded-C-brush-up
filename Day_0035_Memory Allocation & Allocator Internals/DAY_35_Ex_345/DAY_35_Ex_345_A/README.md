# Exercise 345 — Transactional allocation with a memory budget

Objective and requirements: Replace a buffer only if peak old+new allocation fits the byte budget. Simulate allocation failure and preserve the old object.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
