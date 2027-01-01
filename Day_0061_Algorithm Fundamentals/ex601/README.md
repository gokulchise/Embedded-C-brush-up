# Exercise 601

Question
Count operations in a nested loop where the inner pass starts at n elements and halves its
length after each pass. Show why the total is linear, not n log n.
Answer | Core principle
A nested loop is not automatically quadratic. Here the pass lengths are n, floor(n/2), floor(n/4),
and so on. Their sum is at least n and less than 2n for positive n, by the geometric-series bound.
Thus the total is Theta(n), even though the outer loop has Theta(log n) iterations. An exact
identity is sum floor(n/2^k) = 2n - popcount(n), where popcount is the number of set bits.
Design steps
1. Use a pass length initially equal to n.
2. Count one operation for each item in the current pass.
3. Halve the pass length after processing it.
4. Verify the exact identity using a separate bit counter.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
