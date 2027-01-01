# Exercise 621

Question
Use two binary boundary searches to find the entire run of a repeated ID and count its
occurrences.
Answer | Core principle
In a nondecreasing array, all occurrences of one key are contiguous. The half-open equal range
is [lower_bound(key),upper_bound(key)). Subtracting the start from the end yields the number
of matches. If the key is absent, both positions are identical and the count is zero. No linear
scan is needed for the count even if there are many duplicates. Enumerating the matches costs
additional Theta(k) for k matches.
Design steps
1. Calculate the lower boundary with strict less-than.
2. Calculate the upper boundary with less-than-or-equal.
3. Compute end-start, which is nonnegative for sorted input.
4. Return both endpoints and test absent keys and repeated values.

See the original workbook for worked examples.
