# Exercise 598

Question
Find a channel identifier by scanning an unsorted array. Measure comparisons for first, last and
missing keys. Derive the mean for uniformly distributed successful searches.
Answer | Core principle
Linear search compares each element in order until a match occurs. For n > 0, best-case
comparisons equal 1 and worst-case comparisons equal n. If every position is equally likely and
values are unique, the mean is (1+2+...+n)/n = (n+1)/2. A missing key requires n comparisons.
Worst and uniform-success expected time are Theta(n); best time is Theta(1). Auxiliary space is
constant. The expected value depends on the stated distribution.
Design steps
1. Initialize the comparison count to zero.
2. Visit each element from index 0 to n-1.
3. Increment before comparing; return on a match.
4. Enumerate all successful keys and one absent key.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
