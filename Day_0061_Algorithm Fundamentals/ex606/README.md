# Exercise 606

Question
Build a sorted copy of a fixed unsorted sensor ID table using insertion sort. Compare cumulative
key comparisons for repeated linear and binary queries, including the sorting cost. Derive the
first query count at which sorting pays off for a repeated miss.
Answer | Core principle
An algorithm choice depends on the entire workload, not only query complexity. Insertion sort
has worst-case Theta(n squared) key comparisons and shifts; binary queries then cost O(log n)
probes each. Linear search requires no preprocessing and costs O(n) comparisons per query.
For a fixed missing key below the minimum, if a sort costs S comparisons and binary needs B
probes while linear needs L comparisons per query, sorted search uses fewer counted
operations when Q(L-B) > S. When L>B, the first integer Q is floor(S/(L-B))+1. Here a midpoint
probe and sort comparison are counted as equal abstract units; memory moves and additional
relational tests are excluded.
Design steps
1. Copy the original IDs, then count insertion-sort key comparisons.
2. Check that the sorted copy contains exactly the original unique IDs.
3. Compare linear and binary lookup membership for every key in the test range.
4. Compute cumulative cost for Q repeated misses and verify the strict crossover.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
