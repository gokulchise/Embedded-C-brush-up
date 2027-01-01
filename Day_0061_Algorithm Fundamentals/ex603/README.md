# Exercise 603

Question
Reverse a sensor sample array in place and into a separate destination. Compare total storage,
auxiliary working storage and data-movement costs.
Answer | Core principle
Both reversal methods perform linear work. In-place reversal swaps symmetric elements using
one temporary element, so auxiliary storage is Theta(1). Out-of-place reversal writes n
elements into a separate destination: output storage is Theta(n), while auxiliary working
storage excluding the output is Theta(1). If the destination is a scratch copy used to preserve
the input, the extra memory relative to an in-place design is Theta(n). Clearly state which
storage your complexity claim includes.
Design steps
1. For in-place reversal, swap i with n-1-i for i < n/2.
2. For copied reversal, assign dst[i] = src[n-1-i].
3. Use separate nonoverlapping source and destination arrays.
4. Compare both results to the expected reversed sequence.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
