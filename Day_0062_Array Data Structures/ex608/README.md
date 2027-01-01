# Exercise 608

Question
Calculate sum, minimum and maximum of a nonempty uint16_t sample array in a single pass.
Preserve the output for an empty array.
Answer | Core principle
Traversal visits elements once in index order. Initialize minimum and maximum from the first
element, not from an arbitrary sentinel. A uint64_t sum can hold up to UINT64_MAX /
UINT16_MAX samples at full scale; the function rejects longer extents. Updating all three
statistics in a single scan avoids repeated memory passes. The algorithm has Theta(n) time and
Theta(1) auxiliary space. The output structure is committed only when all checks pass.
Design steps
1. Reject null pointers and empty arrays.
2. Initialize a local statistics structure from the first element.
3. Accumulate each value and compare against both extrema.
4. Publish the completed statistics after the loop.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
