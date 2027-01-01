# Exercise 412 — Incremental ones-complement checksum across chunks

Objective: Checksum bytes 00 01 F2 03 F4 F5 F6 F7; compare every split point.

Explanation: Retain an unmatched high byte across chunk boundaries; fold carry after each word.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
