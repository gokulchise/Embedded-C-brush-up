# Exercise 616

Question
Build an array-backed registry of unique sensor IDs in insertion order. Support add, remove and
lookup without allocation. Verify operation histories against a separate reference model.
Answer | Core principle
The registry uses a fixed array and logical length. Add searches for duplicates before checking
and committing the append; remove searches and shifts the remaining suffix. Lookup returns
the matching index or len. All operations are bounded by capacity, use constant auxiliary space
and preserve the unique-ID and length invariants. Add and remove take O(n) time because
lookup is linear; stable removal also shifts at most n-1 elements. A test model uses membership
flags with insertion ranks and enumerates event histories to verify each return value, order and
length.
Design steps
1. Use a capacity of three and four possible IDs for exhaustive tests.
2. Reject duplicate and full additions; reject removal of missing IDs.
3. Preserve insertion order using stable deletion.
4. Enumerate six-operation histories over eight possible add/remove events and compare each
state.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
