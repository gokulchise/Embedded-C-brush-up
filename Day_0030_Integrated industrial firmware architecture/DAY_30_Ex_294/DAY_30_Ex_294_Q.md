Exercise 294 — Budgeted Cooperative Event Scheduling

Objective: 
	Limit the number of event callbacks executed during each application iteration.

Input: 
	Seven pending events; processing budget = three events.
	
	Iteration 1 		=> 4 pending 
	Iteration 2 		=> 1 pending 
	Iteration 3 		=> 0 pending 
	
Actual output:
	7 events drained with budget 3: 3, 3, 1: PASS


Explanation: 
	A processing budget prevents one event handler workload from monopolizing the cooperative main loop.