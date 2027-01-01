# 631 — Binary insertion sort

Question: Use upper-bound search in the sorted prefix before shifting.

Analysis: O(N log N) comparisons, O(N^2) worst-case moves, stable; O(1) auxiliary.

Test all arrays of length 0–7 over values -1, 0, 1, plus a demonstration. The qsort oracle checks exact sorted values. Stability is an algorithm property here; record-level stability is explicitly tested in 635–636.
