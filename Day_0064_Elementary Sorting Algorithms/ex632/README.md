# 632 — Stable selection sort by rotation

Question: Select the first minimum and rotate it into position instead of swapping.

Analysis: O(N^2) comparisons and worst-case moves, stable; O(1) auxiliary.

Test all arrays of length 0–7 over values -1, 0, 1, plus a demonstration. The qsort oracle checks exact sorted values. Stability is an algorithm property here; record-level stability is explicitly tested in 635–636.
