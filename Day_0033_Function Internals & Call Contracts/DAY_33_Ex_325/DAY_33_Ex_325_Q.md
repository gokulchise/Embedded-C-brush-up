Exercise 325 — Explicit Continuation and Resumable Computation

Objective: 
	Process a large calculation in small, budgeted iterations without blocking the main application.
	
typedef struct
{
    const uint32_t *a;
    size_t n;
    size_t next;
    uint64_t sum;
    bool done;
    bool failed;

} Job;


Input: 
	Seven elements, processing budget of three elements per iteration.
	
	Iteration 1 									3 / 7 processed 	
	(1)		(2)		(3)		4		5		6		7	
	
	Iteration 2 									6 / 7 processed 
	(1)		(2)		(3)		(4)		(5)		(6)		7
	
	Iteration 3 									7 / 7 processed 
	(1) 	(2)		(3)		(4)		(5)		(6)		(7)
	
Actual output:
	Progress: 3, 6, 7; sum=28
	Continuation and budget: PASS


Explanation: 
	Save the current processing position and accumulated result between calls. Publish the final result only after computation completes.

Application: 
	Cooperative scheduling, nonblocking firmware and incremental data processing.