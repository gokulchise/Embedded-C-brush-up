# Exercise 615

Question
Insert m external samples at position p in a bounded array. Shift the suffix only once and
preserve state on invalid input.
Answer | Core principle
Bulk insertion expands a gap of m elements by shifting the suffix from [p,len) to [p+m,len+m).
Validate p <= len and m <= capacity-len before any writes; the subtraction avoids overflowing
len+m during validation. memmove handles overlapping source and destination within the
array. The new samples are copied from a separate external array. Time is Theta(len-p+m) for
nonempty insertion; auxiliary working space is constant at the algorithm level, excluding the
external source.
Design steps
1. Check capacity invariant and position.
2. Reject a count exceeding remaining capacity.
3. Use memmove for the overlapping suffix shift.
4. Copy the external nonoverlapping samples and commit length.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
