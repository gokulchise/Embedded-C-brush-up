# Exercise 618

Question
Search a sorted table for an exact ID. Use [lo,hi) bounds and avoid midpoint overflow.
Answer | Core principle
Binary search discards a portion of a sorted sequence after each midpoint comparison. The
candidate interval [lo,hi) includes lo but excludes hi. The invariant is that any existing match
remains inside this interval unless already returned. mid = lo + (hi-lo)/2 stays inside the range
without adding two potentially large indices. On a mismatch, setting lo=mid+1 or hi=mid
strictly reduces the range. Worst-case time is Theta(log(n+1)); auxiliary space is constant. This
exact-match variant may return any duplicate.
Design steps
1. Start with lo=0 and hi=n.
2. While lo<hi, calculate mid and compare the value.
3. Discard the lower or upper part according to ascending order.
4. Return n if the interval becomes empty.

See the original workbook for worked examples.
