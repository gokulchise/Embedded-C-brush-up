# Exercise 443 — Deterministic generated tests and reproducible seed replay

**Question:** Use an explicit 32-bit seed to generate byte vectors, test XOR checksum chunk equivalence and replay the same sequence.

**Explanation:** The same seed generates identical vectors. Print the seed and signature for reproducibility. Pass a decimal seed as an optional argument.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
