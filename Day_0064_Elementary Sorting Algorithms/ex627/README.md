# 627 — Bubble sort with adjacent exchanges

Question: Sort a fixed array in ascending order using adjacent swaps. Compare every output to qsort.

Analysis: Worst and best time O(N^2); stable, O(1) auxiliary storage.

Test all arrays of length 0–7 over values -1, 0, 1, plus a demonstration. The qsort oracle checks exact sorted values. Stability is an algorithm property here; record-level stability is explicitly tested in 635–636.
