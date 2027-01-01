# Exercise 624

Question
Implement an exponential lower-bound search for a sorted sensor ID table, particularly when
queries are near the beginning.
Answer | Core principle
Exponential search probes indices 1, 2, 4, 8 and so on to bracket the lower boundary, then
performs binary search within that bracket. The first element is handled separately. If a probe is
smaller than the key, all preceding positions are excluded. If the probe is at least the key, the
boundary cannot be beyond it. Clamp growth before doubling to avoid overflowing size_t or
probing outside the array. For boundary position p, work is O(log(p+2)), with worst-case
O(log(n+1)) and constant auxiliary space.
Design steps
1. Handle empty input and the first element.
2. Expand a probe while it is inside n and the value is smaller.
3. Clamp the next probe to n before overflow is possible.
4. Search [lo,hi) with hi including the last in-range probe.

See the original workbook for worked examples.
