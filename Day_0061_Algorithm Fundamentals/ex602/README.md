# Exercise 602

Question
For every query in a batch of m queries, search an ascending array of n unique IDs. Count
midpoint probes and derive the batch worst-case complexity when m = n.
Answer | Core principle
Binary search maintains a half-open candidate range [lo, hi). Each midpoint probe either finds
the key or removes at least half of the remaining candidates, leaving at most floor(k/2)
elements when k were present. Its worst-case probe count is floor(log2(n))+1 for n > 0.
Repeating this search m times has O(m log(n+1)) worst-case work. When m=n and each query
misses below the minimum, the bound is tight: Theta(n log n). Iterative search uses constant
auxiliary storage.
Design steps
1. Keep the sorted input unchanged throughout the batch.
2. Compute mid = lo + (hi - lo)/2 to avoid addition overflow.
3. Discard the appropriate half after a failed probe.
4. Sum midpoint probes over n queries and compare with the halving bound.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
