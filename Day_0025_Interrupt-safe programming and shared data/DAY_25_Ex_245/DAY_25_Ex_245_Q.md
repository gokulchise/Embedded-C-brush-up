Exercise 245 — Fenwick Tree for Bounded Cumulative Counts

Objective: 
	Implement efficient cumulative count updates and range queries using a Binary Indexed Tree.

Input:
	Counts: 1, 2, 3, 4, 5, 6, 7, 8


Actual output:
	Prefix(5)=15; range(3..5)=12
	All checks: PASS


Explanation: 
	Each tree node stores a partial sum. Prefix sums can be combined to calculate the total count within a selected range.

Complexity: 
	O(log N) updates and queries.