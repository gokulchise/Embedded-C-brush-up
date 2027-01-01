# Exercise 414 — Bounded COBS decoding with transactional output

Objective: Decode 03 11 22 02 33 into 11 22 00 33; reject malformed data and insufficient output capacity.

Explanation: Decode into temporary bounded storage; no delimiter byte is included in the input.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
