# Exercise 416 — Capstone: Variable-length sequence and packed sensor frame

Objective: Decode version 1, canonical ULEB128 sequence, two signed 12-bit samples, CRC-8. Preserve previous result on failure.

Explanation: Validate exact length, sequence encoding and CRC before publishing the temporary frame.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
