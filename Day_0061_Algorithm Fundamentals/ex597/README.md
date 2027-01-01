# Exercise 597

Question
Implement a checked sensor-channel lookup. Count the number of array element reads for valid
and invalid channel indices. Explain why this is O(1).
Answer | Core principle
An algorithm is a finite sequence of operations that solves a specified problem. Time complexity
describes how its operation count grows as input size n increases. Big-O is an asymptotic upper
bound; Theta is a tight bound. With a valid array and direct indexing, one element read is
sufficient regardless of the number of channels. The bounds check also takes constant work.
Thus the worst-case time is Theta(1) and auxiliary space is Theta(1). This is a count in an
abstract machine model, not a measured CPU cycle count.
Design steps
1. Define n as the number of readable array elements.
2. Reject a null pointer or index outside [0, n).
3. Read exactly one element and publish it after validation.
4. Count element reads; compare a small and a large array.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
