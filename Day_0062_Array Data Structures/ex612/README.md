# Exercise 612

Question
Implement constant-time deletion from an array when the order of remaining records is
irrelevant. Compare it with stable deletion.
Answer | Core principle
An unordered array can remove position p by copying the last active element into p and
reducing len. Only one existing element is copied when p is not the last position; no shift is
needed. Time and auxiliary space are Theta(1). The resulting set of values is the original
multiset minus the removed occurrence, but sequence order is not preserved. Any external
index referring to the moved record must be updated.
Design steps
1. Check p < len <= capacity.
2. Save the removed value.
3. If p is not the last index, replace it with the final element.
4. Decrement len and publish the removed value.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
