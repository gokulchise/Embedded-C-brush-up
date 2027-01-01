# Exercise 617

Question
Implement a search for the first matching sensor ID. Return the length as a not-found sentinel.
Analyze the best and worst cases.
Answer | Core principle
Linear search examines the active sequence from index zero onward. No sorting is required.
Returning the first matching index defines deterministic behavior for duplicates. The sentinel n
is outside every valid index [0,n). A match at index k requires k+1 comparisons; a missing key
requires n. Best case for a nonempty array is constant work, worst case Theta(n), and auxiliary
space Theta(1).
Design steps
1. Accept a readable array of n elements; an empty array requires no dereference.
2. Compare one element per iteration and return immediately on equality.
3. Return n after exhausting the sequence.
4. Verify duplicates, absence, the first and last elements, and empty input.

See the original workbook for worked examples.
