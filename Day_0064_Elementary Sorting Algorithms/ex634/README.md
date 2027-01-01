# 634 — Shell sort with halving gaps

Question: Perform gapped insertion sort using gaps N/2, N/4, ..., 1.

Analysis: O(N^2) worst case for this gap sequence; O(1) auxiliary; not stable.

Test all arrays of length 0–7 over values -1, 0, 1, plus a demonstration. The qsort oracle checks exact sorted values. Stability is an algorithm property here; record-level stability is explicitly tested in 635–636.
