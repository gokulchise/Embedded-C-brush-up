# Exercise 301 — Portable signed wire decoding without narrowing traps

**Objective:** Decode signed two's-complement big-endian 16-bit data into int32_t without implementation-defined unsigned-to-signed narrowing.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
