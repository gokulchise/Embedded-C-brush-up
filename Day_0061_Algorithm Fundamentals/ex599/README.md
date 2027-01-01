# Exercise 599

Question
Count all unique unordered pairs of sensor channels and identify equal readings. Derive the
comparison count for nested loops that skip self-pairs and reversed duplicates.
Answer | Core principle
For each index i, only compare j > i. The inner loop runs n-1-i times, so the total is
(n-1)+(n-2)+...+1 = n(n-1)/2. The leading quadratic term dominates and the count is Theta(n
squared), although half of the ordered pairs are skipped. Doubling n approximately quadruples
work. Space remains constant when counting matches rather than storing them. For n=0 or 1,
no pair exists.
Design steps
1. Loop over i from 0 to n-1.
2. Loop over j from i+1 to n-1.
3. Count one comparison per distinct unordered pair.
4. Check the formula for every tested input size.

See original PDF for full explanation. Run from this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o exercise && ./exercise`. Keep assertions enabled.
