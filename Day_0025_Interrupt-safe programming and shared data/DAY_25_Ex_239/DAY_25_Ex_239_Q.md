Exercise 239 — Stable Merge of Two Sorted Sample Streams

Objective: 
	Merge two timestamp-ordered sensor streams while preserving their internal ordering.

Input:
	Stream A: 1, 3, 5
	Stream B: 2, 3


Actual output:
	1A 2B 3A 3B 5A
	Stable merge: PASS


Explanation: 
	When timestamps match, select the sample from stream A first. Validate destination capacity before merging.

Complexity: 
	O(N + M).