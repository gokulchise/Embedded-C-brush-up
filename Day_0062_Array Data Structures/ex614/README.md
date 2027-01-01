# Exercise 614

Question
Rotate an array left by k elements using constant auxiliary storage. Handle empty arrays and k
greater than the length.
Answer | Core principle
Left rotation transforms A B into B A, where A is the first k elements and B is the remaining
suffix. Reverse A, reverse B, then reverse the entire array. Reversing the concatenation
reverses the order of the two segments and restores each segment internally. Reduce k modulo
n only after handling n=0. Each reversal takes linear time in its segment length, so the total is
Theta(n) for a nonzero effective rotation, with Theta(1) auxiliary storage.
Design steps
1. Return immediately for n=0.
2. Normalize k = k % n; skip if k=0.
3. Reverse the first k and the remaining n-k elements.
4. Reverse the entire array; compare with an index-based oracle.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
