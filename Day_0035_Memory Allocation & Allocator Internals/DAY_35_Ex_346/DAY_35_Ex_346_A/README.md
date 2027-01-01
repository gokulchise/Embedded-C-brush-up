# Exercise 346 — Capstone: Bounded contiguous-block byte allocator

Objective and requirements: Implement a 128-byte allocator with 16 fixed eight-byte blocks, checked contiguous allocation, metadata validation, size/offset handles, double-free rejection, and bounded byte access. First-fit allocation; no heap.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
