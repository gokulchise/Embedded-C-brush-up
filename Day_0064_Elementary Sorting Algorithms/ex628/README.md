# 628 — Early-exit bubble sort

Question: Stop as soon as a complete pass makes no swaps.

Analysis: Best O(N), worst O(N^2), stable; O(1) auxiliary.

Test all arrays of length 0–7 over values -1, 0, 1, plus a demonstration. The qsort oracle checks exact sorted values. Stability is an algorithm property here; record-level stability is explicitly tested in 635–636.
