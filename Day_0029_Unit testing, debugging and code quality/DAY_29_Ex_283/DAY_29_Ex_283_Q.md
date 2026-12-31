Exercise 283 — Bounded Recovery Attempts and Exponential Backoff

Objective: 
	Automatically retry a failed operation with progressively increasing delays and a fixed retry budget.
	
	Attempt 1 	=> 0 ms 
	Attempt 2 	=> 100 ms 
	Attempt 3 	=> 300 ms 
	Attempt 4 	=> 700 ms 
	Retry intervals double from 100 to 200 to 400 ms.
	
Actual output:
	Attempt times: 0, 100, 300, 700 ms; budget: PASS


Explanation: 
	Limit recovery attempts to prevent indefinite retry loops.