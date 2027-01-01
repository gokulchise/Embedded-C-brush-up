# Exercise 836 — Capstone: Dual-frequency vibration classifier

## Practical question
Classify 32-sample blocks at 3200 Hz as NONE, 400 Hz, 800 Hz or MIXED using Goertzel bins 4 and 8 after DC removal. Inputs finite within +/-4095 counts. Use amplitude threshold 20 counts per bin, inclusive. This models coherent tones, not a safety-certified vibration alarm.

Complexity: O(N) time for two bins, O(N) input and O(1) auxiliary.

Build: `gcc -std=c11 -Wall -Wextra -Werror main.c -lm -o exercise`

Run with assertions enabled. See output.txt for actual host results.
