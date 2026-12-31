Exercise 244 — Sliding-Window Maximum Using a Monotonic Deque

Objective: 	
	Calculate the maximum value in each consecutive three-sample window efficiently.

Input:
	int samples[] = {1, 3, -1, -3, 5, 3, 6, 7};
	
	
	8
	
												*(7)
	
	6									*(6)
	
						*(5)	*(5)
	
	4
	
		*(3)	*(window maximum - 3)
	
	2
		1		2		3		4		5		6	
	
Actual output:
	3 3 5 5 6 7
	Deque/reference agreement: PASS


Complexity: 
	O(N) total processing time.

Application: 
	Peak current detection, sensor processing and moving-window monitoring.