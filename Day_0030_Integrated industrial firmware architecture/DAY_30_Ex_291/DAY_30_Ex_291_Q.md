Exercise 291 — Explicit Restart Policy and Output Permission

Objective: 
	Prevent automatic actuator restart after a fault condition.
	
Normal operation			[ Relay ON ]
	|
Fault detected				[ Relay OFF ]
	|
Fault condition recovered	[ Relay OFF ]
	|
RESET command				[ Relay OFF ]
	|
New START command			[ Relay ON ]


Actual output:
	Trip, no automatic restart, reset then START: PASS


Explanation: 
	Clearing a fault and commanding an actuator to run are separate operations.