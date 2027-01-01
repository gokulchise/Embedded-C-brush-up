# Exercise 609

Question
Design a bounded array of sensor IDs with a capacity of eight. Append values without dynamic
allocation, reject overflow and preserve existing entries on failure.
Answer | Core principle
An array-backed collection separates physical capacity from logical length. Only indices below
len belong to the active sequence. The invariant 0 <= len <= capacity must hold before and
after every operation. Append writes to index len and increments len only when a spare slot
exists. The operation is Theta(1) time and auxiliary space; storage is fixed at compile time.
Rejection at capacity preserves all active elements.
Design steps
1. Define a structure containing the array and logical length.
2. Check len < capacity before writing.
3. Store the new element at len.
4. Increment len and test full-capacity rejection.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
