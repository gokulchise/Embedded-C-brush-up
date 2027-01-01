# Exercise 625

Question
Find a key in a cyclic rotation of a strictly increasing sequence, without rearranging the data.
Answer | Core principle
A rotated sorted sequence has at most one discontinuity. At every binary-search step at least
one side of the midpoint is sorted. Compare the target with the endpoints of that sorted side to
decide whether it can contain the target. Keep the other side if it cannot. With distinct keys,
each iteration eliminates about half the candidates; worst-case time is logarithmic and extra
space constant. This method is useful for a fully populated circular snapshot of unique ordered
sequence values.
Design steps
1. Use a half-open interval [lo,hi); check equality at mid.
2. If a[lo] <= a[mid], the left half is sorted.
3. Otherwise the right half is sorted; use a[hi-1] as the last value.
4. Discard the half that cannot contain the target.

See the original workbook for worked examples.
