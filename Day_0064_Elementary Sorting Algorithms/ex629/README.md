# 629 — Selection sort and swap count

Question: Select the smallest remaining element and exchange it with the current position.

Analysis: O(N^2) comparisons, at most N-1 swaps, generally unstable; O(1) auxiliary.

Test all arrays of length 0–7 over values -1, 0, 1, plus a demonstration. The qsort oracle checks exact sorted values. Stability is an algorithm property here; record-level stability is explicitly tested in 635–636.
