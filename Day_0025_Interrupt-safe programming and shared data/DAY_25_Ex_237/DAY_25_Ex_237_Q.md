
Exercise 237 — Lower Bound and Duplicate-Aware Binary Search

Objective: 
	Find the first occurrence and complete range of duplicate values in a sorted array.

Input:
	int samples[] = {1, 3, 3, 3, 7, 9};
	int key = 3;
	
	[0]		[1]		[2]		[3]		[4]		[5]
	1		3		3		3		7		9
	Lower bound = 1, upper bound = 4, duplicate count = 3.
	
Actual output:
	Key 3: range [1,4)
	All checks: PASS


Complexity: 
	O(log N).