# Exercise 623

Question
Implement the first index with value <= key in a nonincreasing array of thresholds.
Answer | Core principle
Binary boundary search depends on a monotonic predicate, not specifically ascending numeric
order. In a descending array, the predicate a[i] <= key becomes true at some boundary and
remains true afterward. When a midpoint exceeds the key, discard it and all preceding items.
Otherwise keep it as a possible boundary. This is useful for priority thresholds stored highest
first. Worst-case time is logarithmic; auxiliary space is constant.
Design steps
1. Declare the nonincreasing order precondition.
2. Use [lo,hi) and compute the safe midpoint.
3. Move lo when a[mid] > key, otherwise move hi.
4. Return the first qualifying index or n.

See the original workbook for worked examples.
