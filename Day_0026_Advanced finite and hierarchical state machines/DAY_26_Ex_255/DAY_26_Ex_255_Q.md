Exercise 255 — Dirty-State Tracking and Debounced Persistence

Objective: 
	Reduce unnecessary Flash writes by saving configuration changes only after a 100 ms quiet period.
	
	typedef struct
	{
		Record current;
		Record saved;
		bool dirty;
		uint32_t changed;
	} Settings;


	
	Change 1 		Change 2 					Save 
		+--------------+--------------------------+
		0 ms 		   25 ms 				      125 ms 
					          100 ms quiet period

	- Illustrative timing: each new configuration change restarts the quiet period.
	

Actual output:
	Debounce, rollover, retry and no redundant write: PASS


Explanation: 
	Clear the dirty flag only after a successful save. A failed write retains the pending change for retry.