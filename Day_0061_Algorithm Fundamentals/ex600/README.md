# Exercise 600

Question
Count how many integer divisions by two reduce a positive input to zero. Explain the
relationship to log2(n) and binary-search iteration bounds.
Answer | Core principle
Each loop replaces n with floor(n/2), removing its least significant binary digit. For n >= 1 the
number of iterations is floor(log2(n))+1, the number of binary digits needed to represent n. For
zero it is zero. This is Theta(log n) for growing positive n, with constant extra memory. A binary
search has a related halving recurrence, although its exact comparisons depend on the
implementation and the key.
Design steps
1. Initialize an iteration counter.
2. Divide the remaining integer by two until zero.
3. Compare with an independent range-of-powers test.
4. Test zero, powers of two and immediately preceding values.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
