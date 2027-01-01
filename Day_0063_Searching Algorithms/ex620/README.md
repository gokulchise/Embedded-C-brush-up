# Exercise 620

Question
Implement upper_bound and explain how its equality rule differs from lower_bound.
Answer | Core principle
Upper bound is the first position p containing a value greater than the key. Values at or before
the key belong to the left partition. The only algorithmic change from lower bound is the
comparison <= instead of <. Consequently the boundary follows all matching elements rather
than preceding them. This is useful when appending a new equal-key item after existing ones or
when counting readings at or below a limit. Complexity is logarithmic time and constant
auxiliary space.
Design steps
1. Use ascending sorted input and [0,n).
2. Move lo to mid+1 when the midpoint is <= key.
3. Otherwise move hi to mid.
4. Return the converged position; validate against a linear count.

See the original workbook for worked examples.
