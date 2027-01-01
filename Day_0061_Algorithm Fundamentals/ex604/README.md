# Exercise 604

Question
Simulate a vector that doubles capacity whenever it is full. Count insertion writes and relocation
copies for 1 to 1024 appended elements. Compare worst individual cost with amortized cost.
Answer | Core principle
With capacities 1,2,4,8,..., each growth copies the old elements. Across N appends, all
relocation counts sum to 1+2+4+... up to the last old capacity, which is less than 2N. Adding N
insertion writes gives fewer than 3N element writes in total. Therefore the amortized cost is
Theta(1) per append, although a growth-triggering append can cost Theta(N). Unlike
average-case analysis, this aggregate bound requires no probability distribution.
Design steps
1. Start with conceptual capacity 1 and zero elements.
2. If full, account for copying all existing elements and double capacity.
3. Count one write for each newly appended element.
4. Verify the cumulative relocation identity: capacity minus one.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
