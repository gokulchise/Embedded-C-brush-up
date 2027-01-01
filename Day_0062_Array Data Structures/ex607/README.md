# Exercise 607

Question
Explain how an array occupies memory. Implement a checked element-offset calculation for a
uint16_t ADC sample array.
Answer | Core principle
C arrays consist of consecutive elements of the same type, with no gaps between elements
beyond any padding already included in sizeof the element type. For an array a of n elements,
&a[i] is a + i for 0 <= i < n. Its byte offset from the beginning is i * sizeof a[0]. The one-past
pointer a+n may be formed but not dereferenced. A checked offset calculation rejects an
out-of-range index and an unrepresentable byte extent before multiplication. Index access and
arithmetic require Theta(1) time and auxiliary space.
Design steps
1. Accept the element count and index as size_t.
2. Reject index >= n, or n > SIZE_MAX / sizeof(uint16_t).
3. Calculate the offset only after validation.
4. Compare against pointer differences within a real array.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
