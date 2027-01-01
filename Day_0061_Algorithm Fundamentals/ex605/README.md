# Exercise 605

Question
Given n sorted sensor identifiers and a permitted number of midpoint probes or element visits,
determine if linear or binary search can guarantee completion within that abstract budget.
Answer | Core principle
A hard operation budget must be compared to a worst-case bound, not a measured average.
Linear search needs at most n element comparisons; the binary search from Exercise 602 needs
at most floor(log2(n))+1 midpoint probes for nonempty input. Both are zero for empty input. A
budget equal to the bound is sufficient in the abstract model. Real-time admission needs
separately established per-operation worst-case costs, overhead, interruption and memory
access timing.
Design steps
1. Compute the linear bound as n.
2. Compute the binary bound by repeatedly halving n.
3. Compare each bound with the budget using <=.
4. Exhaustively verify measured probes across sorted keys and misses.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
