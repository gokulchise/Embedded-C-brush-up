# Exercise 306 — Capstone: bounded portable diagnostic record view

**Objective:** Decode a diagnostic frame (version, id, big-endian tick, signed 16-bit reading, payload length, payload) without casting wire bytes to structs. Reject invalid version, length, null pointers; return a borrowed payload view only on success.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
