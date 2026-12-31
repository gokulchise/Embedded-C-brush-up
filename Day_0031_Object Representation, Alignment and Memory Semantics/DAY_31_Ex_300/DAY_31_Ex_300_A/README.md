# Exercise 300 — Native unaligned loads through memcpy

**Objective:** Load a native uint32_t from a possibly unaligned byte buffer after checking bounds. Do not cast the buffer to a uint32_t pointer.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
