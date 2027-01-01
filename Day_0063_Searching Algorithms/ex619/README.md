# Exercise 619

Question
Implement lower_bound on a nondecreasing integer array; return an insertion position even if
the key is absent.
Answer | Core principle
Lower bound finds the first index p for which a[p] >= key, or n if all elements are smaller.
Instead of stopping on equality, it narrows the interval until the boundary is known. Elements
before lo are known to be smaller; elements at or beyond hi are known not to be smaller. This
partition invariant handles duplicates, missing keys and empty arrays. Insertion at p preserves
sorted order if capacity is available. Time is logarithmic and auxiliary space constant.
Design steps
1. Initialize the half-open search interval.
2. If a[mid] < key, move lo past mid.
3. Otherwise retain mid as a possible boundary by setting hi=mid.
4. Return lo when bounds meet; verify both partitions.

See the original workbook for worked examples.
